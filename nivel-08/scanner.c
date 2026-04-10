#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "scanner.h"

static FILE *sourceFile = NULL;
static int currentLine = 1;

// Function to lookup keywords
static int checkKeyword(const char *lexeme) {
    if (strcmp(lexeme, "programa") == 0) return TOK_PROGRAMA;
    if (strcmp(lexeme, "inicio") == 0) return TOK_INICIO;
    if (strcmp(lexeme, "fim") == 0) return TOK_FIM;
    if (strcmp(lexeme, "inteiro") == 0) return TOK_INTEIRO;
    if (strcmp(lexeme, "flutuante") == 0) return TOK_FLUTUANTE;
    if (strcmp(lexeme, "leia") == 0) return TOK_LEIA;
    if (strcmp(lexeme, "escreva") == 0) return TOK_ESCREVA;
    if (strcmp(lexeme, "escreval") == 0) return TOK_ESCREVAL;
    if (strcmp(lexeme, "senao") == 0) return TOK_SENAO;
    if (strcmp(lexeme, "fimse") == 0) return TOK_FIMSE;
    if (strcmp(lexeme, "fimenquanto") == 0) return TOK_FIMENQUANTO;
    if (strcmp(lexeme, "fimpara") == 0) return TOK_FIMPARA;
    if (strcmp(lexeme, "e") == 0) return TOK_E;
    if (strcmp(lexeme, "ou") == 0) return TOK_OU;
    if (strcmp(lexeme, "nao") == 0) return TOK_NAO;
    if (strcmp(lexeme, "se") == 0) return TOK_SE;
    if (strcmp(lexeme, "entao") == 0) return TOK_ENTAO;
    if (strcmp(lexeme, "enquanto") == 0) return TOK_ENQUANTO;
    if (strcmp(lexeme, "faca") == 0) return TOK_FACA;
    if (strcmp(lexeme, "para") == 0) return TOK_PARA;
    if (strcmp(lexeme, "de") == 0) return TOK_DE;
    if (strcmp(lexeme, "ate") == 0) return TOK_ATE;
    if (strcmp(lexeme, "passo") == 0) return TOK_PASSO;
    if (strcmp(lexeme, "div") == 0) return TOK_DIV;
    return TOK_ID;
}

void initScanner(const char *filename) {
    sourceFile = fopen(filename, "r");
    if (!sourceFile) {
        perror("Error opening source file");
        exit(1);
    }
    currentLine = 1;
}

void closeScanner() {
    if (sourceFile) {
        fclose(sourceFile);
        sourceFile = NULL;
    }
}

Token getNextToken() {
    Token token;
    token.type = TOK_ERROR;
    token.lexeme[0] = '\0';
    token.line = currentLine;

    if (!sourceFile) {
        token.type = TOK_EOF;
        return token;
    }

    int c;

    // State machine loop
    int state = 0;
    int lexLen = 0;

    while (1) {
        c = fgetc(sourceFile);

        switch (state) {
            case 0: // Initial State
                if (c == EOF) {
                    token.type = TOK_EOF;
                    strcpy(token.lexeme, "EOF");
                    return token;
                }
                
                if (c == '\n') {
                    currentLine++;
                    token.line = currentLine;
                    continue; // Stay in state 0
                }
                
                if (isspace(c)) {
                    continue; // Skip whitespaces
                }

                // Identifiers or Keywords: [A-Za-z_][A-Za-z_0-9]*
                if (isalpha(c) || c == '_') {
                    token.lexeme[lexLen++] = (char)c;
                    state = 1;
                }
                // Numbers: [0-9]+
                else if (isdigit(c)) {
                    token.lexeme[lexLen++] = (char)c;
                    state = 2;
                }
                // Symbols and Operators
                else if (c == '+') { token.type = TOK_MAIS; token.lexeme[0] = '+'; token.lexeme[1] = '\0'; return token; }
                else if (c == '-') { token.type = TOK_MENOS; token.lexeme[0] = '-'; token.lexeme[1] = '\0'; return token; }
                else if (c == '*') { token.type = TOK_MULT; token.lexeme[0] = '*'; token.lexeme[1] = '\0'; return token; }
                else if (c == '(') { token.type = TOK_ABRE_PAR; token.lexeme[0] = '('; token.lexeme[1] = '\0'; return token; }
                else if (c == ')') { token.type = TOK_FECHA_PAR; token.lexeme[0] = ')'; token.lexeme[1] = '\0'; return token; }
                else if (c == ',') { token.type = TOK_VIRGULA; token.lexeme[0] = ','; token.lexeme[1] = '\0'; return token; }
                else if (c == ';') { token.type = TOK_PONTO_VIRGULA; token.lexeme[0] = ';'; token.lexeme[1] = '\0'; return token; }
                else if (c == '=') { token.type = TOK_IGUAL; token.lexeme[0] = '='; token.lexeme[1] = '\0'; return token; }
                // Assignment <- or Error or <= or < or <>
                else if (c == '<') {
                    state = 3;
                }
                // > or >=
                else if (c == '>') {
                    state = 9;
                }
                // Comments or division using '/' (since DIV is a keyword, assume single slash is unexpected unless comment)
                else if (c == '/') {
                    state = 4;
                }
                else {
                    // Unknown character error
                    token.type = TOK_ERROR;
                    token.lexeme[0] = (char)c;
                    token.lexeme[1] = '\0';
                    return token;
                }
                break;

            case 1: // Identifiers and Keywords
                if (isalnum(c) || c == '_') {
                    if (lexLen < MAX_LEXEME_LEN - 1) {
                        token.lexeme[lexLen++] = (char)c;
                    }
                } else {
                    ungetc(c, sourceFile);
                    token.lexeme[lexLen] = '\0';
                    token.type = checkKeyword(token.lexeme);
                    return token;
                }
                break;

            case 2: // Numeric Literals
                if (isdigit(c)) {
                    if (lexLen < MAX_LEXEME_LEN - 1) {
                        token.lexeme[lexLen++] = (char)c;
                    }
                } else if (c == '.') {
                    if (lexLen < MAX_LEXEME_LEN - 1) {
                        token.lexeme[lexLen++] = (char)c;
                    }
                    state = 8; // Switch to float parsing
                } else {
                    ungetc(c, sourceFile);
                    token.lexeme[lexLen] = '\0';
                    token.type = TOK_NUM_INT;
                    return token;
                }
                break;

            case 3: // Less-than / Assignment / Not Equal / Less or Equal
                if (c == '-') {
                    token.type = TOK_ATRIB;
                    strcpy(token.lexeme, "<-");
                    return token;
                } else if (c == '=') {
                    token.type = TOK_MENOR_IGUAL;
                    strcpy(token.lexeme, "<=");
                    return token;
                } else if (c == '>') {
                    token.type = TOK_DIFERENTE;
                    strcpy(token.lexeme, "<>");
                    return token;
                } else {
                    ungetc(c, sourceFile);
                    token.type = TOK_MENOR;
                    strcpy(token.lexeme, "<");
                    return token;
                }
                break;

            case 4: // Slash found, checking for comments
                if (c == '/') {
                    // Single line comment //
                    state = 5;
                } else if (c == '*') {
                    // Block comment /*
                    state = 6;
                } else {
                    // Just a slash? Not defined as an operator (division is keyword "div")
                    // But in case we need it, token error.
                    ungetc(c, sourceFile);
                    token.type = TOK_ERROR;
                    strcpy(token.lexeme, "/");
                    return token;
                }
                break;

            case 5: // Single line comment body
                if (c == '\n') {
                    currentLine++;
                    token.line = currentLine;
                    state = 0; // Return to initial state
                } else if (c == EOF) {
                    token.type = TOK_EOF;
                    strcpy(token.lexeme, "EOF");
                    return token;
                }
                break;

            case 6: // Block comment body
                if (c == '*') {
                    state = 7;
                } else if (c == '\n') {
                    currentLine++;
                } else if (c == EOF) {
                    // Error: Unclosed comment
                    token.type = TOK_ERROR;
                    strcpy(token.lexeme, "Unclosed Comment");
                    return token;
                }
                break;

            case 7: // Block comment potential closing
                if (c == '/') {
                    state = 0; // Comment closed, back to initial
                } else if (c == '*') {
                    // Still seeing *, stay in state 7 (e.g. /**/)
                } else {
                    if (c == '\n') currentLine++;
                    state = 6; // Back to block comment body
                }
                break;

            case 8: // Float Literals
                if (isdigit(c)) {
                    if (lexLen < MAX_LEXEME_LEN - 1) {
                        token.lexeme[lexLen++] = (char)c;
                    }
                } else {
                    ungetc(c, sourceFile);
                    token.lexeme[lexLen] = '\0';
                    token.type = TOK_NUM_FLOAT;
                    return token;
                }
                break;

            case 9: // Greater-than or Greater-Equal
                if (c == '=') {
                    token.type = TOK_MAIOR_IGUAL;
                    strcpy(token.lexeme, ">=");
                    return token;
                } else {
                    ungetc(c, sourceFile);
                    token.type = TOK_MAIOR;
                    strcpy(token.lexeme, ">");
                    return token;
                }
                break;
        }
    }
}

const char* getTokenName(int type) {
    switch (type) {
        case TOK_PROGRAMA: return "TOK_PROGRAMA";
        case TOK_INICIO: return "TOK_INICIO";
        case TOK_FIM: return "TOK_FIM";
        case TOK_INTEIRO: return "TOK_INTEIRO";
        case TOK_FLUTUANTE: return "TOK_FLUTUANTE";
        case TOK_LEIA: return "TOK_LEIA";
        case TOK_ESCREVA: return "TOK_ESCREVA";
        case TOK_ESCREVAL: return "TOK_ESCREVAL";
        case TOK_SENAO: return "TOK_SENAO";
        case TOK_FIMSE: return "TOK_FIMSE";
        case TOK_FIMENQUANTO: return "TOK_FIMENQUANTO";
        case TOK_FIMPARA: return "TOK_FIMPARA";
        case TOK_E: return "TOK_E";
        case TOK_OU: return "TOK_OU";
        case TOK_NAO: return "TOK_NAO";
        case TOK_MAIS: return "TOK_MAIS";
        case TOK_MENOS: return "TOK_MENOS";
        case TOK_MULT: return "TOK_MULT";
        case TOK_DIV: return "TOK_DIV";
        case TOK_ATRIB: return "TOK_ATRIB";
        case TOK_ABRE_PAR: return "TOK_ABRE_PAR";
        case TOK_FECHA_PAR: return "TOK_FECHA_PAR";
        case TOK_VIRGULA: return "TOK_VIRGULA";
        case TOK_PONTO_VIRGULA: return "TOK_PONTO_VIRGULA";
        case TOK_MAIOR: return "TOK_MAIOR";
        case TOK_MENOR: return "TOK_MENOR";
        case TOK_IGUAL: return "TOK_IGUAL";
        case TOK_DIFERENTE: return "TOK_DIFERENTE";
        case TOK_MAIOR_IGUAL: return "TOK_MAIOR_IGUAL";
        case TOK_MENOR_IGUAL: return "TOK_MENOR_IGUAL";
        case TOK_SE: return "TOK_SE";
        case TOK_ENTAO: return "TOK_ENTAO";
        case TOK_ENQUANTO: return "TOK_ENQUANTO";
        case TOK_FACA: return "TOK_FACA";
        case TOK_PARA: return "TOK_PARA";
        case TOK_DE: return "TOK_DE";
        case TOK_ATE: return "TOK_ATE";
        case TOK_PASSO: return "TOK_PASSO";
        case TOK_ID: return "TOK_ID";
        case TOK_NUM_INT: return "TOK_NUM_INT";
        case TOK_NUM_FLOAT: return "TOK_NUM_FLOAT";
        case TOK_EOF: return "TOK_EOF";
        default: return "TOK_ERROR";
    }
}
