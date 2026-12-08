#include <stdio.h>
#include "4.1.h"

int load_corpus(const char *path, uint64_t *counts,
                       uint64_t *total, size_t *distinct)
{
    FILE *file = fopen(path, "rb");
    if (file == NULL)
        return 0;

    wint_t character;
    while ((character = fgetwc(file)) != WEOF) {
        if (character >= UNICODE_LIMIT ||
            (character >= 0xD800 && character <= 0xDFFF)) {
            fclose(file);
            return 0;
        }
        if (counts[character]++ == 0)
            ++*distinct;
        ++*total;
    }
    int valid = !ferror(file) && *total > 0;
    fclose(file);
    return valid;
}

int load_sample(const char *path, const Symbol *symbols, size_t distinct, Sample *sample)
{
    FILE *file = fopen(path, "rb");
    if (file == NULL)
        return 0;

    sample->bits = 0;
    for (size_t i = 0; i < SAMPLE_SIZE; ++i) {
        wint_t character = fgetwc(file);
        if (character == WEOF) {
            fclose(file);
            return 0;
        }

        size_t index = 0;
        while (index < distinct && (wint_t)symbols[index].character != character)
            ++index;
        if (index == distinct) {
            fclose(file);
            return 0;
        }
        sample->matches[i] = &symbols[index];
        sample->bits += symbols[index].length;
    }

    int end = fgetwc(file) == WEOF && !ferror(file);
    long bytes = ftell(file);
    fclose(file);
    if (!end || bytes <= 0)
        return 0;

    sample->bytes = bytes;
    return 1;
}
