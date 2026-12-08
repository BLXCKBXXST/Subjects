#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include "4.1.h"
#include "../../lab-viewer.h"

int main(int argc, char **argv)
{
    const char *corpus = "labs/4.1-shannon/support/data/war-and-peace.txt";
    const char *sample_path = "labs/4.1-shannon/support/data/sample.txt";
    const char *tree = "build/4.1-shannon-tree.svg";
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

    if (!make_codes(symbols, distinct, total)) {
        fputs("Не хватает памяти для накопленных вероятностей.\n", stderr);
        free(symbols);
        return EXIT_FAILURE;
    }
    Sample sample;
    int ok = load_sample(sample_path, symbols, distinct, &sample);
    if (!ok) {
        fprintf(stderr, "Нужен файл из 100 символов алфавита корпуса: %s\n", sample_path);
    } else {
        print_results(symbols, distinct, total, &sample);
        ok = save_tree(tree, symbols, distinct);
        if (!ok)
            fprintf(stderr, "Не удалось сохранить кодовое дерево: %s\n", tree);
    }
    free(symbols);
    if (ok && argc == 1 && getenv("SAOD_NO_BROWSER") == NULL)
        ok = openLabPage("labs/4.1-shannon/4.1-view.html");
    return ok && !ferror(stdout) ? EXIT_SUCCESS : EXIT_FAILURE;
}
