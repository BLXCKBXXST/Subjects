#include <stdio.h>
#include <stdlib.h>
#include "4.4.h"

struct Node {
    struct Node *child[2];
    wchar_t character;
    int leaf;
    unsigned x;
};

static void label(FILE *file, wchar_t character)
{
    if (character == L' ')
        fputs("ПРОБЕЛ", file);
    else if (character == L'\n')
        fputs("LF", file);
    else if (character < 32 || character == 127 || character == 0xFFFE || character == 0xFFFF)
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

    if (node->leaf) {
        fprintf(file, "<rect x=\"%u\" y=\"%u\" width=\"84\" height=\"28\" rx=\"7\"/>"
                      "<text x=\"%u\" y=\"%u\">",
                node->x - 42, y - 14, node->x, y);
        label(file, node->character);
        fputs("</text>\n", file);
    } else {
        fprintf(file, "<circle cx=\"%u\" cy=\"%u\" r=\"13\"/>\n", node->x, y);
    }
}

Node *build_tree(const Symbol *symbols, size_t distinct)
{
    size_t capacity = 1;
    for (size_t i = 0; i < distinct; ++i) {
        size_t length = symbols[i].length;
        if (length == 0 || length > MAX_BITS || length > SIZE_MAX - capacity)
            return NULL;
        capacity += length;
    }
    if (distinct == 0)
        return NULL;

    Node *root = calloc(capacity, sizeof(*root));
    if (root == NULL)
        return NULL;

    size_t used = 1;
    for (size_t i = 0; i < distinct; ++i) {
        Node *node = root;
        for (size_t j = 0; j < symbols[i].length; ++j) {
            char bit = symbols[i].code[j];
            if (node->leaf || (bit != '0' && bit != '1')) {
                free(root);
                return NULL;
            }
            Node **child = &node->child[bit - '0'];
            if (*child == NULL)
                *child = &root[used++];
            node = *child;
        }
        if (symbols[i].code[symbols[i].length] != '\0' ||
            node->leaf || node->child[0] != NULL || node->child[1] != NULL) {
            free(root);
            return NULL;
        }
        node->character = symbols[i].character;
        node->leaf = 1;
    }
    return root;
}

int decode_tree(const Node *root, const char *encoded, size_t bits,
                wchar_t *decoded, size_t length)
{
    if (root == NULL)
        return 0;

    const Node *node = root;
    size_t count = 0;
    for (size_t i = 0; i < bits; ++i) {
        char bit = encoded[i];
        if (bit != '0' && bit != '1')
            return 0;
        node = node->child[bit - '0'];
        if (node == NULL)
            return 0;

        if (node->leaf) {
            if (count == length)
                return 0;
            decoded[count++] = node->character;
            node = root;
        }
    }
    return node == root && count == length;
}

int save_tree(const char *path, Node *root)
{
    if (root == NULL)
        return 0;
    FILE *file = fopen(path, "w");
    if (file == NULL)
        return 0;

    unsigned leaves = 0, height = 0;
    layout(root, 0, &leaves, &height);
    fprintf(file, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%u\" height=\"%u\">\n",
            leaves * 92 + 4, 64 * height + 80);
    fputs("<title>Кодовое дерево Гилберта-Мура</title>\n"
          "<style>svg{background:#f8fafc} path{stroke:#64748b;fill:none}"
          "circle,rect{fill:#e0f2fe;stroke:#0369a1}"
          "text{fill:#0f172a;font:14px sans-serif;text-anchor:middle;"
          "dominant-baseline:middle}</style>\n", file);
    draw(file, root, 38);
    fputs("</svg>\n", file);
    int written = !ferror(file);
    return fclose(file) == 0 && written;
}
