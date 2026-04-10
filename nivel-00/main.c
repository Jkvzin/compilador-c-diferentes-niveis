#include <stdio.h>
#include "scanner.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <source_file.simples>\n", argv[0]);
        return 1;
    }

    initScanner(argv[1]);
    Token t;
    do {
        t = getNextToken();
        printf("Line %d | Token: %-20s | Lexeme: '%s'\n", t.line, getTokenName(t.type), t.lexeme);
    } while (t.type != TOK_EOF && t.type != TOK_ERROR);

    closeScanner();
    return 0;
}
