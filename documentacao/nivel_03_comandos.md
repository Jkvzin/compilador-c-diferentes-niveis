# Nível 03: Roteamento Básico e Comandos I/O

## 1. PRD Utilizado
A arquitetura demandava estabelecer um consumidor mestre para o bloco principal de algoritmos:
`<comandos> ::= { <comando> }`
Junto à implementação das primitivas de Entrada e Saída (I/O):
`<cmd_leia> ::= "leia" ID`
`<cmd_escreva> ::= ("escreva" | "escreval") <expressao>`

## 2. Como Funciona a Implementação
Foi introduzida a dupla de métodos interativos **`parse_comandos()`** (no plural) e **`parse_comando()`** (no singular). 
- **`parse_comandos()`**: Mantém o cursor travado consumindo comandos de forma iterativa (`while()`) até encontrar *delimitadores de bloco* listados gramaticalmente (tags como `fim`, mas prevendo tokens de controle aninhados que ainda seriam criados posteriormente, como `senao`, `fimse`, `fimenquanto` e `fimpara`). Isso viabiliza o isolamento de escopos de código dentro de um laço infinito sem que o compilador vaze dados.
- **`parse_comando()`**: Age como roteador inicial. Avalia o `token.type` e encaminha a requisição de Parsing para as rotinas especialistas de validação (ex: `parse_cmd_leia()` verifica isoladamente que todo "leia", obrigatoriamente tem um ID em seguida).
