#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include "4.2.h"
#include "../../lab-viewer.h"

int main(int argc, char **argv)
{
    const char *corpus = "labs/4.1-shannon/support/data/war-and-peace.txt";
    const char *trees[] = {"build/4.2-fano-tree.svg", "build/4.2-fano-a2-tree.svg"};
    if (argc == 1) {
        if (!initLabPaths(argv[0]))
            return EXIT_FAILURE;
    } else if (argc == 4) {
        corpus = argv[1];
        trees[0] = argv[2];
        trees[1] = argv[3];
    } else {
        fprintf(stderr, "Запуск: %s КОРПУС.txt ДЕРЕВО.svg ДЕРЕВО-А2.svg\n", argv[0]);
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
        free(counts);
        return EXIT_FAILURE;
    }
    for (size_t character = 0, i = 0; character < UNICODE_LIMIT; ++character) {
        if (counts[character] > 0) {
            symbols[i].character = (wchar_t)character;
            symbols[i++].count = counts[character];
        }
    }
    free(counts);
    const char *names[] = {"Med из псевдокода", "медиана А2"};
    int ok = 1;
    for (int variant = FANO_MED; ok && variant <= FANO_A2; ++variant) {
        ok = make_codes(symbols, distinct, (Median)variant);
        if (!ok) {
            fputs("Не удалось построить код Фано.\n", stderr);
            break;
        }
        print_results(symbols, distinct, total, names[variant]);
        ok = save_tree(trees[variant], symbols, distinct);
        if (!ok)
            fprintf(stderr, "Не удалось сохранить дерево: %s\n", trees[variant]);
    }
    free(symbols);
    if (ok && argc == 1 && getenv("SAOD_NO_BROWSER") == NULL)
        ok = openLabPage("labs/4.2-fano/4.2-view.html");
    return ok && !ferror(stdout) ? EXIT_SUCCESS : EXIT_FAILURE;
}
