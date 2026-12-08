#include <stdlib.h>
#include "support/4.4.h"

static int by_character(const void *left, const void *right)
{
    const Symbol *a = left;
    const Symbol *b = right;
    return (a->character > b->character) - (a->character < b->character);
}

int make_codes(Symbol *symbols, size_t distinct, uint64_t total)
{
    if (distinct == 0 || total == 0 || total > UINT64_MAX / 2)
        return 0;

    /* The alphabet is ordered by Unicode code point. */
    qsort(symbols, distinct, sizeof(*symbols), by_character);
    uint64_t cumulative = 0;
    const uint64_t denominator = 2 * total;

    for (size_t i = 0; i < distinct; ++i) {
        Symbol *symbol = &symbols[i];
        /* Q_i = p_1 + ... + p_(i-1) + p_i/2. Store its numerator. */
        uint64_t Q = 2 * cumulative + symbol->count;
        cumulative += symbol->count;

        /* L_i = ceil(-log2(p_i)) + 1, using exact comparisons. */
        unsigned length = 1;
        for (uint64_t weight = symbol->count; weight < total; weight *= 2)
            ++length;
        if (length > MAX_BITS)
            return 0;

        /* Read the first L_i bits after the binary point.
           Q >= denominator - Q is the test 2*Q >= denominator. */
        for (unsigned j = 0; j < length; ++j) {
            if (Q >= denominator - Q) {
                symbol->code[j] = '1';
                Q -= denominator - Q;
            } else {
                symbol->code[j] = '0';
                Q += Q;
            }
        }
        symbol->code[length] = '\0';
        symbol->length = length;
    }
    return 1;
}
