#ifndef PARSER_H
#define PARSER_H

#include "scanner.h"

// Variavel global: token atual sendo analisado
extern Token token_atual;

// Funcoes auxiliares
void proximo_token();
void esperar(int esperado);

// Regras da Gramatica (Nivel 1)
void parse_programa();
void parse_declaracoes();
void parse_comandos();
void parse_expressao();

#endif // PARSER_H
