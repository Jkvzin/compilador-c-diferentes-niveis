#ifndef LEX_H
#define LEX_H

// Keywords
#define TOK_PROGRAMA     1
#define TOK_INICIO       2
#define TOK_FIM          3
#define TOK_INTEIRO      4
#define TOK_FLUTUANTE    20
#define TOK_LEIA         5
#define TOK_ESCREVA      6
#define TOK_ESCREVAL     22
#define TOK_SENAO        23
#define TOK_FIMSE        24
#define TOK_FIMENQUANTO  25
#define TOK_FIMPARA      26
#define TOK_E            27
#define TOK_OU           28
#define TOK_NAO          29
#define TOK_SE           36
#define TOK_ENTAO        37
#define TOK_ENQUANTO     38
#define TOK_FACA         39
#define TOK_PARA         40
#define TOK_DE           41
#define TOK_ATE          42
#define TOK_PASSO        43

// Operators and Symbols
#define TOK_MAIS         7
#define TOK_MENOS        8
#define TOK_MULT         9
#define TOK_DIV          10
#define TOK_ATRIB        11 // <-
#define TOK_ABRE_PAR     12
#define TOK_FECHA_PAR    13
#define TOK_VIRGULA      14
#define TOK_PONTO_VIRGULA 15
#define TOK_MAIOR        30 // >
#define TOK_MENOR        31 // <
#define TOK_IGUAL        32 // =
#define TOK_DIFERENTE    33 // <>
#define TOK_MAIOR_IGUAL  34 // >=
#define TOK_MENOR_IGUAL  35 // <=

// Dynamic Tokens
#define TOK_ID           16
#define TOK_NUM_INT      17
#define TOK_NUM_FLOAT    21

// End of File
#define TOK_EOF          18

// Error token (internal use)
#define TOK_ERROR        19

#endif // LEX_H
