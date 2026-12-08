#include <stdlib.h>
#include "support/4.2.h"

static int by_frequency(const void *left, const void *right)
{
    const Symbol *a = left, *b = right;
    if (a->count != b->count)
        return a->count > b->count ? -1 : 1;
    return (a->character > b->character) - (a->character < b->character);
}

/* P[i] is represented by its numerator count: all probabilities have
   the same denominator. The steps and indices follow slide 38. */
static size_t Med(const Symbol P[], size_t L, size_t R)
{
    uint64_t SL = 0;
    for (size_t i = L; i < R; ++i)
        SL = SL + P[i].count;
    uint64_t SR = P[R].count;
    size_t m = R;
    while (SL >= SR) {
        m = m - 1;
        SL = SL - P[m].count;
        SR = SR + P[m].count;
    }
    return m;
}

/* Weighted median from A2, lab 3.9. */
static size_t MedA2(const Symbol P[], size_t L, size_t R)
{
    uint64_t wes = 0, sum = 0;
    size_t i;
    for (i = L; i <= R; ++i)
        wes = wes + P[i].count;
    for (i = L; i <= R; ++i) {
        if (2 * sum < wes && 2 * (sum + P[i].count) >= wes)
            break;
        sum = sum + P[i].count;
    }
    return i;
}

/* Slide 37: k is the number of bits already assigned. Code columns
   1..k in the pseudocode correspond to indices 0..k-1 in C. */
static int Fano(Symbol P[], size_t L, size_t R, unsigned k, Median median)
{
    if (L < R) {
        if (k == MAX_BITS)
            return 0;
        k = k + 1;
        size_t m = median == FANO_MED ? Med(P, L, R) : MedA2(P, L, R);
        if (m < L || m >= R)
            return 0;
        for (size_t i = L; i <= R; ++i) {
            if (i <= m) {
                P[i].code[k - 1] = '0';
                P[i].length = P[i].length + 1;
            } else {
                P[i].code[k - 1] = '1';
                P[i].length = P[i].length + 1;
            }
            P[i].code[k] = '\0';
        }
        if (!Fano(P, L, m, k, median))
            return 0;
        if (!Fano(P, m + 1, R, k, median))
            return 0;
    }
    return 1;
}

int make_codes(Symbol *symbols, size_t distinct, Median median)
{
    if (distinct == 0)
        return 0;
    qsort(symbols, distinct, sizeof(*symbols), by_frequency);
    for (size_t i = 0; i < distinct; ++i) {
        symbols[i].length = 0;
        symbols[i].code[0] = '\0';
    }
    return Fano(symbols, 0, distinct - 1, 0, median);
}
