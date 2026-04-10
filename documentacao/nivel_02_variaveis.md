# Nível 02: Declarações de Variáveis

## 1. PRD Utilizado
O objetivo do Nível 2 era processar as declarações de memória da gramática:
`<declaracoes> ::= { <tipo> <lista_id> }`
`<tipo> ::= "inteiro" | "flutuante"`
`<lista_id> ::= ID { "," ID }`

## 2. Como Funciona a Implementação
Dentro da função **`parse_declaracoes()`**, o parser entra num laço `while` que verifica continuamente se o primeiro token de uma linha é `TOK_INTEIRO` ou `TOK_FLUTUANTE`. 
Caso positivo, ele chama a sub-rotina **`parse_lista_id()`**. Essa função usa outro laço interno para capturar uma variável `TOK_ID` obrigatoriamente, e então, de forma opcional (usando vírgulas), permite definir múltiplas variáveis (`x, y, z`) na mesma linha.

A arquitetura baseada em loops (`while`) dentro do escopo ao invés de recursão pura linear (`declaracao -> declaracao`) ajuda a aliviar a pilha de execução (call stack) do compilador em C.
