#include "morse.h"

int main(void) {
    char line[4096], output[4096];
    size_t n = 0;
    if (!read_line(line, sizeof line)) return 1;

    for (char *token = strtok(line, " \t"); token; token = strtok(NULL, " \t")) {
        if (strcmp(token, "/") == 0) {
            output[n++] = ' ';
        } else if (strcmp(token, "//") == 0) {
            output[n++] = '.';
            output[n++] = ' ';
        } else {
            char ch = decode_symbol(token);
            if (!ch) {
                fprintf(stderr, "Invalid Morse symbol: %s\n", token);
                return 1;
            }
            output[n++] = ch;
        }
    }
    output[n] = '\0';
    puts(output);
    return 0;
}
