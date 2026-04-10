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

int eh_tipo() {
    return (token_atual.type == TOK_INTEIRO || token_atual.type == TOK_FLUTUANTE);
}

void parse_declaracao() {
    if (eh_tipo()) {
        proximo_token();
    } else {
        printf("Erro sintatico na linha %d: encontrou '%s', mas esperava um tipo (inteiro ou flutuante)\n",
               token_atual.line, token_atual.lexeme);
        exit(1);
    }
    
    esperar(TOK_ID);
    
    while (token_atual.type == TOK_VIRGULA) {
        esperar(TOK_VIRGULA);
        esperar(TOK_ID);
    }
}

void parse_declaracoes() {
    while (eh_tipo()) {
        parse_declaracao();
    }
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
