#include <stdlib.h>
#include <string.h>
#include "support/4.3.h"

typedef char CodeWord[MAX_BITS + 1];

static int by_frequency(const void *left, const void *right)
{
    const Symbol *a = left;
    const Symbol *b = right;
    if (a->count != b->count)
        return a->count > b->count ? -1 : 1;
    return (a->character > b->character) - (a->character < b->character);
}

/* Slide 30: insert before equal weights. The loop stops at the insertion slot. */
static size_t Up(uint64_t P[], size_t n, uint64_t q)
{
    size_t j = 1;
    for (size_t i = n - 1; i >= 2; --i) {
        if (P[i - 1] <= q) {
            P[i] = P[i - 1];
        } else {
            j = i;
            break;
        }
    }
    P[j] = q;
    return j;
}

/* Slide 31: restore the two rows that shared the same prefix. */
static int Down(CodeWord C[], unsigned L[], size_t n, size_t j)
{
    char S[MAX_BITS + 1];
    unsigned length = L[j];
    if (length == MAX_BITS)
        return 0;
    strcpy(S, C[j]);

    for (size_t i = j; i <= n - 2; ++i) {
        strcpy(C[i], C[i + 1]);
        L[i] = L[i + 1];
    }

    strcpy(C[n - 1], S);
    strcpy(C[n], S);
    C[n - 1][length] = '0';
    C[n][length] = '1';
    C[n - 1][length + 1] = '\0';
    C[n][length + 1] = '\0';
    L[n - 1] = length + 1;
    L[n] = length + 1;
    return 1;
}

/* Slide 29. Rows start at 1; bit columns in C start at 0. */
static int Huffman(uint64_t P[], CodeWord C[], unsigned L[], size_t n)
{
    if (n == 2) {
        strcpy(C[1], "0");
        L[1] = 1;
        strcpy(C[2], "1");
        L[2] = 1;
        return 1;
    }

    uint64_t q = P[n - 1] + P[n];
    size_t j = Up(P, n, q);
    if (!Huffman(P, C, L, n - 1))
        return 0;
    return Down(C, L, n, j);
}

int make_codes(Symbol *symbols, size_t distinct)
{
    if (distinct == 0)
        return 0;
    if (distinct == 1) {
        strcpy(symbols[0].code, "0");
        symbols[0].length = 1;
        return 1;
    }

    qsort(symbols, distinct, sizeof(*symbols), by_frequency);
    uint64_t *P = malloc((distinct + 1) * sizeof(*P));
    CodeWord *C = malloc((distinct + 1) * sizeof(*C));
    unsigned *L = malloc((distinct + 1) * sizeof(*L));
    int ok = 0;

    if (P != NULL && C != NULL && L != NULL) {
        /* Probabilities share a denominator, so their numerators suffice. */
        for (size_t i = 1; i <= distinct; ++i)
            P[i] = symbols[i - 1].count;
        ok = Huffman(P, C, L, distinct);
        if (ok) {
            for (size_t i = 1; i <= distinct; ++i) {
                strcpy(symbols[i - 1].code, C[i]);
                symbols[i - 1].length = L[i];
            }
        }
    }
    free(P);
    free(C);
    free(L);
    return ok;
}
