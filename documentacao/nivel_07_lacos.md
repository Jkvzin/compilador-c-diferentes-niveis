# Nível 07: Laços de Repetição (Enquanto e Para)

## 1. PRD Utilizado
Focado nos controles iterativos estáticos e relativos, o projeto final de roteamento condicional lida com sub-sintaxes pesadas e com grande margem para o usuário originar "syntax errors", exigindo total controle de exceções:
- `<cmd_enquanto> ::= "enquanto" <expressao> "faca" <comandos> "fimenquanto"`
- `<cmd_para> ::= "para" ID "de" <expressao> "ate" <expressao> "passo" <expressao> "faca" <comandos> "fimpara"`

## 2. Como Funciona a Implementação
Para **`parse_cmd_enquanto()`**, injetamos um simples loop empacotador baseando-se no `expressao` para extrair os comparativos do While acompanhado logicamente das esperas do delimitador nativo.
Já **`parse_cmd_para()`** destaca-se por necessitar invocar a mágica de predição matemática com uma "chamada tripla" do modelo `parse_expressao()`. Como essa cascata entende o momento onde seu número/operação cessa, podemos avaliar `de EXPRESSAO`, `ate EXPRESSAO` e iterar `passo EXPRESSAO` em $O(1)$ lendo as variáveis separadoras da linguagem com coesão exata, isolando assim lógicas iterativas pesadas diretamente para a validação de LL(1)!
