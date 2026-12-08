#include <stdio.h>
#include "4.2.h"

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
