# Nível 01: O Esqueleto do Programa (Program Shell)

## 1. PRD Utilizado
Este nível implementou a casca básica do programa, baseando-se na regra principal da linguagem:
`<programa> ::= "programa" ID [ <declaracoes> ] "inicio" [ <comandos> ] "fim"`
Neste momento inicial, o foco era apenas capturar as palavras reservadas globais e delimitar o escopo léxico do arquivo.

## 2. Como Funciona a Implementação
A função **`parse_programa()`** é a porta de entrada da sintaxe. Ela segue as regras do *LL(1) Top-Down*:
1. `esperar(TOK_PROGRAMA)` garante que a primara palavra é "programa".
2. `esperar(TOK_ID)` consome o nome do programa.
3. Processa-se as declarações (estabelecidas no Nível 2).
4. `esperar(TOK_INICIO)` abre o bloco de execução.
5. Processa-se os comandos (estabelecidos no Nível 3).
6. `esperar(TOK_FIM)` fecha o escopo de forma segura.

Essa validação linear garante que qualquer arquivo que não siga esse envelope rígido seja sumariamente rejeitado logo de cara.
