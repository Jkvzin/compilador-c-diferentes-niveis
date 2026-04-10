#ifndef PARSER_H
#define PARSER_H

#include "scanner.h"

// Variavel global: token atual sendo analisado
extern Token token_atual;

// Funcoes auxiliares
void proximo_token();
void esperar(int esperado);

// Regras da Gramatica (Nivel 2)
int eh_tipo();
void parse_programa();
void parse_declaracoes();
void parse_declaracao();
void parse_comando();
void parse_cmd_leia();
void parse_cmd_escreva();
void parse_cmd_se();
void parse_cmd_enquanto();
void parse_cmd_para();
void parse_atribuicao();
void parse_comandos();
void parse_fator();
void parse_expr_multiplicativa();
void parse_expr_aditiva();
int eh_op_relacional(int t);
void parse_expr_relacional();
void parse_expr_logica();
void parse_expressao();

#endif // PARSER_H
