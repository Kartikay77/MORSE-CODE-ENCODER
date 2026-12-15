#include "morse.h"

int main(void) {
    char line[512];
    if (!read_line(line, sizeof line)) return 1;

    for (size_t i = 0; line[i]; ++i) {
        unsigned char ch = (unsigned char)line[i];
        if (ch != ' ' && !encode_symbol(ch)) {
            fprintf(stderr, "Unsupported character at position %zu\n", i + 1);
            return 1;
        }
    }

    for (size_t i = 0; line[i]; ++i) {
        const char *code = line[i] == ' ' ? "/" : encode_symbol((unsigned char)line[i]);
        printf("%s%s", i ? " " : "", code);
    }
    putchar('\n');
    return 0;
}
