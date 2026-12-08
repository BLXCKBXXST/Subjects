#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "4.4.h"
#include "../../lab-viewer.h"

int main(int argc, char **argv)
{
    const char *corpus = "labs/4.1-shannon/support/data/war-and-peace.txt";
    const char *sample_path = "labs/4.1-shannon/support/data/sample.txt";
    const char *tree = "build/4.4-gilbert-moore-tree.svg";
    if (argc == 1) {
        if (!initLabPaths(argv[0]))
            return EXIT_FAILURE;
    } else if (argc == 4) {
        corpus = argv[1];
        sample_path = argv[2];
        tree = argv[3];
    } else {
        fprintf(stderr, "Запуск: %s КОРПУС.txt ФРАГМЕНТ.txt ДЕРЕВО.svg\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (setlocale(LC_CTYPE, "C.UTF-8") == NULL &&
        (setlocale(LC_CTYPE, "") == NULL || MB_CUR_MAX < 4)) {
        fputs("Требуется локаль UTF-8.\n", stderr);
        return EXIT_FAILURE;
    }

    uint64_t *counts = calloc(UNICODE_LIMIT, sizeof(*counts));
    uint64_t total = 0;
    size_t distinct = 0;
    if (counts == NULL || !load_corpus(corpus, counts, &total, &distinct)) {
        fprintf(stderr, "Не удалось прочитать непустой корпус UTF-8: %s\n", corpus);
        free(counts);
        return EXIT_FAILURE;
    }

    Symbol *symbols = calloc(distinct, sizeof(*symbols));
    if (symbols == NULL) {
        fputs("Не хватает памяти для кодовой таблицы.\n", stderr);
        free(counts);
        return EXIT_FAILURE;
    }
    for (size_t character = 0, i = 0; character < UNICODE_LIMIT; ++character) {
        if (counts[character] > 0) {
            symbols[i].character = (wchar_t)character;
            symbols[i].count = counts[character];
            ++i;
        }
    }
    free(counts);

    AverageLengths comparison;
    if (!make_codes(symbols, distinct, total) || !compare_lengths(symbols, distinct, total, &comparison)) {
        fputs("Не удалось построить кодовую таблицу.\n", stderr);
        free(symbols);
        return EXIT_FAILURE;
    }

    Sample sample;
    if (!load_sample(sample_path, symbols, distinct, &sample)) {
        fprintf(stderr, "Нужен файл из 100 символов алфавита корпуса: %s\n", sample_path);
        free(symbols);
        return EXIT_FAILURE;
    }

    char encoded[SAMPLE_SIZE * MAX_BITS + 1];
    size_t written = 0;
    for (size_t i = 0; i < SAMPLE_SIZE; ++i) {
        const Symbol *symbol = sample.matches[i];
        memcpy(encoded + written, symbol->code, symbol->length);
        written += symbol->length;
    }
    encoded[written] = '\0';

    wchar_t decoded[SAMPLE_SIZE];
    Node *root = build_tree(symbols, distinct);
    int ok = root != NULL && decode_tree(root, encoded, sample.bits, decoded, SAMPLE_SIZE);
    for (size_t i = 0; ok && i < SAMPLE_SIZE; ++i)
        ok = decoded[i] == sample.matches[i]->character;
    if (!ok) {
        fputs("Не удалось восстановить исходный фрагмент по дереву.\n", stderr);
    } else {
        print_results(symbols, distinct, total, &comparison, &sample, encoded, decoded);
        ok = save_tree(tree, root);
        if (!ok)
            fprintf(stderr, "Не удалось сохранить кодовое дерево: %s\n", tree);
    }
    free(root);
    free(symbols);
    if (ok && argc == 1 && getenv("SAOD_NO_BROWSER") == NULL)
        ok = openLabPage("labs/4.4-gilbert-moore/4.4-view.html");
    return ok && !ferror(stdout) ? EXIT_SUCCESS : EXIT_FAILURE;
}
