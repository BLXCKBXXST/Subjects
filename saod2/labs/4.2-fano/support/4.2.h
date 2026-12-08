#ifndef SAOD_4_2_H
#define SAOD_4_2_H

#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

enum { UNICODE_LIMIT = 0x110000, MAX_BITS = 64 };
typedef struct {
    wchar_t character;
    uint64_t count;
    unsigned length;
    char code[MAX_BITS + 1];
} Symbol;

typedef enum { FANO_MED, FANO_A2 } Median;
int load_corpus(const char *path, uint64_t *counts, uint64_t *total, size_t *distinct);
int make_codes(Symbol *symbols, size_t distinct, Median median);
void print_results(const Symbol *symbols, size_t distinct, uint64_t total, const char *variant);
int save_tree(const char *path, const Symbol *symbols, size_t distinct);
#endif
