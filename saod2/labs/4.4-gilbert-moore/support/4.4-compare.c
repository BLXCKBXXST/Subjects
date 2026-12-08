#include <stdlib.h>
#include <string.h>
#include "4.4.h"

/* The Makefile builds the original algorithms under distinct function names. */
typedef enum { FANO_MED, FANO_A2 } Median;
int shannon_make_codes(Symbol *symbols, size_t distinct, uint64_t total);
int fano_make_codes(Symbol *symbols, size_t distinct, Median median);

int huffman_make_codes(Symbol *symbols, size_t distinct);

static double average_length(const Symbol *symbols, size_t distinct, uint64_t total)
{
    double average = 0.0;
    for (size_t i = 0; i < distinct; ++i)
        average += (double)symbols[i].count / total * symbols[i].length;
    return average;
}

int compare_lengths(const Symbol *symbols, size_t distinct, uint64_t total, AverageLengths *comparison)
{
    Symbol *copy = malloc(distinct * sizeof(*copy));
    if (copy == NULL)
        return 0;
    memcpy(copy, symbols, distinct * sizeof(*copy));

    int ok = shannon_make_codes(copy, distinct, total);
    if (ok) {
        comparison->shannon = average_length(copy, distinct, total);
        ok = fano_make_codes(copy, distinct, FANO_MED);
    }
    if (ok) {
        comparison->fano = average_length(copy, distinct, total);
        ok = huffman_make_codes(copy, distinct);
    }
    if (ok)
        comparison->huffman = average_length(copy, distinct, total);
    free(copy);
    return ok;
}
