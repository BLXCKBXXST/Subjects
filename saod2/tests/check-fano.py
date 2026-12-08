#!/usr/bin/env python3
"""Check both Fano variants against literal pseudocode and the shared corpus."""
from collections import Counter
from pathlib import Path
import math
import subprocess
import tempfile
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
PROGRAM = ROOT / 'build/4.2-fano'
CORPUS = ROOT / 'labs/4.1-shannon/support/data/war-and-peace.txt'


def run(corpus, directory):
    paths = [directory / 'fano.svg', directory / 'fano-a2.svg']
    result = subprocess.run([str(PROGRAM), str(corpus), *map(str, paths)],
                            text=True, capture_output=True, check=True)
    sections = result.stdout.split('Лабораторная 4.2')[1:]
    assert len(sections) == 2
    tables = []
    for section, svg in zip(sections, paths):
        table = []
        for line in section.splitlines():
            cells = [cell.strip() for cell in line.split('│')[1:-1]]
            if len(cells) == 4 and cells[3].isdigit():
                label, probability, code, length = cells
                char = {'ПРОБЕЛ': ' ', 'LF': '\n'}.get(label, label)
                if char.startswith('U+'):
                    char = chr(int(char[2:], 16))
                assert len(code) == int(length)
                table.append((char, float(probability), code))
        assert table
        codes = sorted(code for _, _, code in table)
        assert len(set(codes)) == len(codes)
        assert all(not b.startswith(a) for a, b in zip(codes, codes[1:]))
        assert math.isclose(sum(2 ** -len(c) for c in codes), 1.0, abs_tol=1e-12)
        tree = ET.parse(svg)
        ns = {'s': 'http://www.w3.org/2000/svg'}
        assert len(tree.findall('.//s:rect', ns)) == len(table)
        tables.append(table)
    return tables


def main():
    subprocess.run(['make', '-C', str(ROOT / 'labs/4.2-fano')], check=True)
    with tempfile.TemporaryDirectory(prefix='saod-fano-') as name:
        directory = Path(name)
        example = directory / 'example.txt'
        # Probabilities from slide 34; expected codes follow slides 37-38 literally.
        example.write_text('a' * 36 + 'b' * 18 + 'c' * 18 + 'd' * 12 + 'e' * 9 + 'f' * 7)
        expected = dict(zip('abcdef', ['00', '01', '100', '101', '110', '111']))
        for table in run(example, directory):
            assert {s: c for s, _, c in table} == expected
            assert math.isclose(sum(p * len(c) for _, p, c in table), 2.46)
        text = CORPUS.read_text()
        counts = Counter(text)
        tables = run(CORPUS, directory)
        for table in tables:
            assert {s for s, _, _ in table} == set(counts)
            assert all(abs(p - counts[s] / len(text)) <= 0.00000000051 for s, p, _ in table)
            encoding = {s: c for s, _, c in table}
            decoding = {c: s for s, _, c in table}
            sample = text[:10000]
            bits = ''.join(encoding[s] for s in sample)
            decoded, prefix = [], ''
            for bit in bits:
                prefix += bit
                if prefix in decoding:
                    decoded.append(decoding[prefix])
                    prefix = ''
            assert not prefix and ''.join(decoded) == sample
            average = sum(counts[s] * len(c) for s, _, c in table) / len(text)
            entropy = -sum(n / len(text) * math.log2(n / len(text)) for n in counts.values())
            assert entropy <= average < entropy + 1
        assert tables[0] == tables[1]
        # Invalid UTF-8 and empty input must fail cleanly.
        for data in (b'', b'\xff'):
            example.write_bytes(data)
            result = subprocess.run([str(PROGRAM), str(example),
                                     str(directory/'bad.svg'), str(directory/'bad-a2.svg')],
                                    capture_output=True)
            assert result.returncode != 0
    print('OK: literal pseudocode fixture, both corpus tables, Kraft, prefix codes, decoding, SVG leaves, invalid input')


if __name__ == '__main__':
    main()
