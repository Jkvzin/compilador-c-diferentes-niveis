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

void parse_expressao() {
    // Stub (Task 1): Consome 1 token representando a expressao ou variavel para nao quebrar a arvore.
    if (token_atual.type != TOK_EOF && token_atual.type != TOK_FIM) {
        proximo_token();
    }
}

void parse_cmd_leia() {
    esperar(TOK_LEIA);
    esperar(TOK_ID);
}

void parse_cmd_escreva() {
    if (token_atual.type == TOK_ESCREVA) {
        proximo_token();
    } else {
        esperar(TOK_ESCREVAL);
    }
    parse_expressao();
}

void parse_atribuicao() {
    esperar(TOK_ID);
    esperar(TOK_ATRIB);
    parse_expressao();
}

void parse_comando() {
    switch (token_atual.type) {
        case TOK_LEIA:
            parse_cmd_leia();
            break;
        case TOK_ESCREVA:
        case TOK_ESCREVAL:
            parse_cmd_escreva();
            break;
        case TOK_ID:
            parse_atribuicao();
            break;
        default:
            printf("Erro sintatico na linha %d: comando invalido ou inesperado, encontrou '%s'\n",
                   token_atual.line, token_atual.lexeme);
            exit(1);
    }
}

void parse_comandos() {
    while (token_atual.type != TOK_FIM && 
           token_atual.type != TOK_SENAO && 
           token_atual.type != TOK_FIMSE && 
           token_atual.type != TOK_FIMENQUANTO && 
           token_atual.type != TOK_FIMPARA && 
           token_atual.type != TOK_EOF) {
        parse_comando();
    }
}

void parse_programa() {
    esperar(TOK_PROGRAMA);
    esperar(TOK_ID);
    
    parse_declaracoes();
    
    esperar(TOK_INICIO);
    
    parse_comandos();
    
    esperar(TOK_FIM);
}
