#ifndef SAOD_4_4_H
#define SAOD_4_4_H

#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

enum { UNICODE_LIMIT = 0x110000, MAX_BITS = 64, SAMPLE_SIZE = 100 };

typedef struct {
    wchar_t character;
    uint64_t count;
    unsigned length;
    char code[MAX_BITS + 1];
} Symbol;

typedef struct {
    const Symbol *matches[SAMPLE_SIZE];
    long bytes;
    size_t bits;
} Sample;

typedef struct {
    double shannon;
    double fano;
    double huffman;
} AverageLengths;

typedef struct Node Node;

int load_corpus(const char *path, uint64_t *counts, uint64_t *total, size_t *distinct);
int load_sample(const char *path, const Symbol *symbols, size_t distinct, Sample *sample);
int make_codes(Symbol *symbols, size_t distinct, uint64_t total);
int compare_lengths(const Symbol *symbols, size_t distinct, uint64_t total, AverageLengths *comparison);
void print_results(const Symbol *symbols, size_t distinct, uint64_t total,
                   const AverageLengths *comparison, const Sample *sample,
                   const char *encoded, const wchar_t decoded[SAMPLE_SIZE]);

Node *build_tree(const Symbol *symbols, size_t distinct);
int decode_tree(const Node *root, const char *encoded, size_t bits, wchar_t *decoded, size_t length);
int save_tree(const char *path, Node *root);

#endif
