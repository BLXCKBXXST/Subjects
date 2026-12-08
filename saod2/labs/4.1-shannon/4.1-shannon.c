#include <stdlib.h>
#include "support/4.1.h"

static int by_frequency(const void *left, const void *right)
{
    const Symbol *a = left;
    const Symbol *b = right;
    if (a->count != b->count)
        return a->count > b->count ? -1 : 1;
    return (a->character > b->character) - (a->character < b->character);
}

int make_codes(Symbol *symbols, size_t distinct, uint64_t total)
{
    qsort(symbols, distinct, sizeof(*symbols), by_frequency);

    /* Q holds the cumulative probability numerators, with denominator total. */
    uint64_t *Q = malloc((distinct + 1) * sizeof(*Q));
    if (Q == NULL)
        return 0;

    Q[0] = 0;
    for (size_t i = 1; i <= distinct; ++i) {
        Symbol *symbol = &symbols[i - 1];
        Q[i] = Q[i - 1] + symbol->count;

        uint64_t weight = symbol->count;
        unsigned L = 0;
        while (weight < total) {
            ++L;
            if (weight >= total - weight)
                break;
            weight += weight;
        }
        symbol->length = L;
    }

    for (size_t i = 1; i <= distinct; ++i) {
        unsigned L = symbols[i - 1].length;
        char *C = symbols[i - 1].code;
        for (unsigned j = 0; j < L; ++j) {
            /* Test 2 * Q[i - 1] >= total without overflowing the product. */
            int bit = Q[i - 1] >= total - Q[i - 1];
            C[j] = (char)('0' + bit);
            if (bit)
                Q[i - 1] -= total - Q[i - 1];
            else
                Q[i - 1] += Q[i - 1];
        }
        C[L] = '\0';
    }

    free(Q);
    return 1;
}
