#ifndef SCANNER_H
#define SCANNER_H

#include "lex.h"

#define MAX_LEXEME_LEN 1024

// Token structure
typedef struct {
    int type;
    char lexeme[MAX_LEXEME_LEN];
    int line;
} Token;

// Scanner API
void initScanner(const char *filename);
Token getNextToken();
void closeScanner();
const char* getTokenName(int type);

#endif // SCANNER_H
