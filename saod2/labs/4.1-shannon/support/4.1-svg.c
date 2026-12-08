#include <stdio.h>
#include <stdlib.h>
#include "4.1.h"

typedef struct Node {
    struct Node *child[2];
    const Symbol *symbol;
    unsigned x;
} Node;

static void label(FILE *file, wchar_t character)
{
    if (character == L' ')
        fputs("ПРОБЕЛ", file);
    else if (character == L'\n')
        fputs("LF", file);
    else if (character < 32 || character == 127)
        fprintf(file, "U+%04X", (unsigned)character);
    else if (character == L'&')
        fputs("&amp;", file);
    else if (character == L'<')
        fputs("&lt;", file);
    else if (character == L'>')
        fputs("&gt;", file);
    else
        fprintf(file, "%lc", (wint_t)character);
}

static unsigned layout(Node *node, unsigned depth, unsigned *next,
                       unsigned *height)
{
    if (depth > *height)
        *height = depth;
    if (node->child[0] == NULL && node->child[1] == NULL)
        return node->x = 48 + 92 * (*next)++;

    unsigned sum = 0, children = 0;
    for (unsigned bit = 0; bit < 2; ++bit) {
        if (node->child[bit] != NULL) {
            sum += layout(node->child[bit], depth + 1, next, height);
            ++children;
        }
    }
    return node->x = sum / children;
}

static void draw(FILE *file, const Node *node, unsigned y)
{
    for (unsigned bit = 0; bit < 2; ++bit) {
        const Node *child = node->child[bit];
        if (child == NULL)
            continue;
        fprintf(file, "<path d=\"M %u %u L %u %u\"/>\n",
                node->x, y + 14, child->x, y + 64 - 14);
        fprintf(file, "<text x=\"%u\" y=\"%u\">%u</text>\n",
                (node->x + child->x) / 2 + 8, y + 34, bit);
        draw(file, child, y + 64);
    }

    if (node->symbol != NULL) {
        fprintf(file, "<rect x=\"%u\" y=\"%u\" width=\"84\" height=\"28\" rx=\"7\"/>"
                      "<text x=\"%u\" y=\"%u\">",
                node->x - 42, y - 14, node->x, y);
        label(file, node->symbol->character);
        fputs("</text>\n", file);
    } else {
        fprintf(file, "<circle cx=\"%u\" cy=\"%u\" r=\"13\"/>\n", node->x, y);
    }
}

int save_tree(const char *path, const Symbol *symbols, size_t distinct)
{
    size_t capacity = 1;
    for (size_t i = 0; i < distinct; ++i)
        capacity += symbols[i].length;
    Node *nodes = calloc(capacity, sizeof(*nodes));
    if (nodes == NULL)
        return 0;

    size_t used = 1;
    for (size_t i = 0; i < distinct; ++i) {
        Node *node = nodes;
        for (const char *bit = symbols[i].code; *bit != '\0'; ++bit) {
            Node **child = &node->child[*bit - '0'];
            if (*child == NULL)
                *child = &nodes[used++];
            node = *child;
        }
        node->symbol = &symbols[i];
    }

    FILE *file = fopen(path, "w");
    if (file == NULL) {
        free(nodes);
        return 0;
    }
    unsigned leaves = 0, height = 0;
    layout(nodes, 0, &leaves, &height);
    fprintf(file, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%u\" height=\"%u\">\n",
            leaves * 92 + 4, 64 * height + 80);
    fputs("<title>Кодовое дерево Шеннона</title>\n"
          "<style>svg{background:#f8fafc} path{stroke:#64748b;fill:none}"
          "circle,rect{fill:#e0f2fe;stroke:#0369a1}"
          "text{fill:#0f172a;font:14px sans-serif;text-anchor:middle;"
          "dominant-baseline:middle}</style>\n", file);
    draw(file, nodes, 38);
    fputs("</svg>\n", file);
    free(nodes);
    int written = !ferror(file);
    return fclose(file) == 0 && written;
}
