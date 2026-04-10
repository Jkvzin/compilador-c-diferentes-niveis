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

void parse_fator() {
    switch (token_atual.type) {
        case TOK_ID:
        case TOK_NUM_INT:
        case TOK_NUM_FLOAT:
            proximo_token();
            break;
        case TOK_ABRE_PAR:
            proximo_token();
            parse_expressao();
            esperar(TOK_FECHA_PAR);
            break;
        case TOK_NAO:
        case TOK_MENOS:
            proximo_token();
            parse_fator();
            break;
        default:
            printf("Erro sintatico na linha %d: esperava expressao ou fator, encontrou '%s'\n",
                   token_atual.line, token_atual.lexeme);
            exit(1);
    }
}

void parse_expr_multiplicativa() {
    parse_fator();
    while (token_atual.type == TOK_MULT || token_atual.type == TOK_DIV) {
        proximo_token();
        parse_fator();
    }
}

void parse_expr_aditiva() {
    parse_expr_multiplicativa();
    while (token_atual.type == TOK_MAIS || token_atual.type == TOK_MENOS) {
        proximo_token();
        parse_expr_multiplicativa();
    }
}

int eh_op_relacional(int t) {
    return t == TOK_MAIOR || t == TOK_MENOR || t == TOK_IGUAL ||
           t == TOK_DIFERENTE || t == TOK_MAIOR_IGUAL || t == TOK_MENOR_IGUAL;
}

void parse_expr_relacional() {
    parse_expr_aditiva();
    if (eh_op_relacional(token_atual.type)) {
        proximo_token();
        parse_expr_aditiva();
    }
}

void parse_expr_logica() {
    parse_expr_relacional();
    while (token_atual.type == TOK_E || token_atual.type == TOK_OU) {
        proximo_token();
        parse_expr_relacional();
    }
}

void parse_expressao() {
    parse_expr_logica();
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

void parse_cmd_se() {
    esperar(TOK_SE);
    parse_expressao();
    esperar(TOK_ENTAO);
    parse_comandos();
    
    if (token_atual.type == TOK_SENAO) {
        proximo_token(); // consome "senao"
        parse_comandos();
    }
    
    esperar(TOK_FIMSE);
}

void parse_cmd_enquanto() {
    esperar(TOK_ENQUANTO);
    parse_expressao();
    esperar(TOK_FACA);
    parse_comandos();
    esperar(TOK_FIMENQUANTO);
}

void parse_cmd_para() {
    esperar(TOK_PARA);
    esperar(TOK_ID);
    esperar(TOK_DE);
    parse_expressao();
    esperar(TOK_ATE);
    parse_expressao();
    esperar(TOK_PASSO);
    parse_expressao();
    esperar(TOK_FACA);
    parse_comandos();
    esperar(TOK_FIMPARA);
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
        case TOK_SE:
            parse_cmd_se();
            break;
        case TOK_ENQUANTO:
            parse_cmd_enquanto();
            break;
        case TOK_PARA:
            parse_cmd_para();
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
