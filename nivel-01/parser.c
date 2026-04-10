#include <stdio.h>
#include <stdlib.h>
#include "parser.h"

Token token_atual;

void proximo_token() {
    token_atual = getNextToken();
}

void esperar(int esperado) {
    if (token_atual.type == esperado) {
        proximo_token();
    } else {
        printf("Erro sintatico na linha %d: encontrou '%s', mas esperava '%s'\n",
               token_atual.line,
               token_atual.lexeme,
               getTokenName(esperado));
        exit(1);
    }
}

void parse_declaracoes() {
    // Vazio no Nivel 1
}

void parse_comandos() {
    // Vazio no Nivel 1
}

void parse_expressao() {
    // Vazio no Nivel 1
}

void parse_programa() {
    esperar(TOK_PROGRAMA);
    esperar(TOK_ID);
    
    parse_declaracoes();
    
    esperar(TOK_INICIO);
    
    parse_comandos();
    
    esperar(TOK_FIM);
}
