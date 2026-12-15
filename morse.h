#ifndef MORSE_H
#define MORSE_H
#include <stdio.h>
#include <string.h>

typedef struct { char ch; const char *code; } MorseSymbol;
static const MorseSymbol MORSE_TABLE[] = {
    {'A',".-"}, {'B',"-..."}, {'C',"-.-."}, {'D',"-.."}, {'E',"."},
    {'F',"..-."}, {'G',"--."}, {'H',"...."}, {'I',".."}, {'J',".---"},
    {'K',"-.-"}, {'L',".-.."}, {'M',"--"}, {'N',"-."}, {'O',"---"},
    {'P',".--."}, {'Q',"--.-"}, {'R',".-."}, {'S',"..."}, {'T',"-"},
    {'U',"..-"}, {'V',"...-"}, {'W',".--"}, {'X',"-..-"}, {'Y',"-.--"}, {'Z',"--.."},
    {'0',"-----"}, {'1',".----"}, {'2',"..---"}, {'3',"...--"}, {'4',"....-"},
    {'5',"....."}, {'6',"-...."}, {'7',"--..."}, {'8',"---.."}, {'9',"----."},
    {'.',".-.-.-"}, {',',"--..--"}, {'?',"..--.."}, {'!',"-.-.--"},
    {'-',"-....-"}, {'/',"-..-."}, {':',"---..."}, {';',"-.-.-."},
    {'(',"-.--."}, {')',"-.--.-"}, {'\'',".----."}, {'"',".-..-."}, {'@',".--.-."}
};
#define MORSE_COUNT (sizeof MORSE_TABLE / sizeof MORSE_TABLE[0])

static inline const char *encode_symbol(unsigned char ch) {
    if (ch >= 'a' && ch <= 'z') ch = (unsigned char)(ch - 'a' + 'A');
    for (size_t i = 0; i < MORSE_COUNT; ++i)
        if (MORSE_TABLE[i].ch == ch) return MORSE_TABLE[i].code;
    return NULL;
}

static inline char decode_symbol(const char *code) {
    for (size_t i = 0; i < MORSE_COUNT; ++i)
        if (strcmp(MORSE_TABLE[i].code, code) == 0) return MORSE_TABLE[i].ch;
    return '\0';
}

/* Read a complete line, rejecting truncation and embedded NUL bytes. */
static inline int read_line(char *buf, size_t capacity) {
    size_t n = 0;
    int c;
    while ((c = getchar()) != EOF && c != '\n') {
        if (c == 0 || n + 1 >= capacity) {
            fputs("Invalid or oversized input line\n", stderr);
            return 0;
        }
        buf[n++] = (char)c;
    }
    if (ferror(stdin)) {
        fputs("Input read failed\n", stderr);
        return 0;
    }
    if (n && buf[n-1] == '\r') --n;
    buf[n] = '\0';
    return 1;
}
#endif
