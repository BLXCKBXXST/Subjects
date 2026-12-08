#define _XOPEN_SOURCE 700
#include <inttypes.h>
#include <math.h>
#include <stdio.h>
#include "4.2.h"
#include "../../lab-table.h"

static void table_header(const int widths[], const char *headers[], int count)
{
    tableBorder(widths, count, "┌", "┬", "┐");
    for (int i = 0; i < count; ++i)
        tableCell(headers[i], widths[i]);
    puts("│");
    tableBorder(widths, count, "├", "┼", "┤");
}

static void symbol_label(char text[32], wchar_t character)
{
    if (character == L' ')
        snprintf(text, 32, "ПРОБЕЛ");
    else if (character == L'\n')
        snprintf(text, 32, "LF");
    else if (wcwidth(character) != 1)
        snprintf(text, 32, "U+%04X", (unsigned)character);
    else
        snprintf(text, 32, "%lc", (wint_t)character);
}

static void print_summary(double kraft, double entropy, double average)
{
    const int widths[] = {18, 16, 16, 16};
    const char *headers[] = {"Сумма Крафта", "Энтропия", "Средняя длина", "Избыточность"};
    char value[32];

    puts("\nХарактеристики кода (длины в битах на символ)");
    table_header(widths, headers, 4);
    snprintf(value, sizeof(value), "%.9f %s 1", kraft, kraft <= 1.0 ? "≤" : ">");
    tableCell(value, widths[0]);
    snprintf(value, sizeof(value), "%.9f", entropy);
    tableCell(value, widths[1]);
    snprintf(value, sizeof(value), "%.9f", average);
    tableCell(value, widths[2]);
    snprintf(value, sizeof(value), "%.9f", average - entropy);
    tableCell(value, widths[3]);
    puts("│");
    tableBorder(widths, 4, "└", "┴", "┘");
}

void print_results(const Symbol *symbols, size_t distinct, uint64_t total, const char *variant)
{
    int widths[] = {12, 12, 14, 6};
    const char *headers[] = {"Символ", "Вероятность", "Кодовое слово", "Длина"};
    double kraft = 0.0, entropy = 0.0, average = 0.0;
    for (size_t i = 0; i < distinct; ++i) {
        const Symbol *symbol = &symbols[i];
        double p = (double)symbol->count / total;
        kraft += ldexp(1.0, -(int)symbol->length);
        entropy -= p * log2(p);
        average += p * symbol->length;
        if ((int)symbol->length > widths[2])
            widths[2] = (int)symbol->length;
    }

    printf("Лабораторная 4.2 · Статический код Фано: %s\n", variant);
    printf("Корпус: %" PRIu64 " символов. Алфавит: %zu символов.\n", total, distinct);
    print_summary(kraft, entropy, average);

    puts("\nКодовая таблица");
    table_header(widths, headers, 4);
    for (size_t i = 0; i < distinct; ++i) {
        const Symbol *symbol = &symbols[i];
        char text[32];
        symbol_label(text, symbol->character);
        tableCell(text, widths[0]);
        snprintf(text, sizeof(text), "%.9f", (double)symbol->count / total);
        tableCell(text, widths[1]);
        tableCell(symbol->code, widths[2]);
        tableInt((int)symbol->length, widths[3]);
        puts("│");
    }
    tableBorder(widths, 4, "└", "┴", "┘");
}
