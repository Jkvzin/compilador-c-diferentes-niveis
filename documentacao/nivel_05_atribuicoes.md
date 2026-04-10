# Nível 05: Atribuições

## 1. PRD Utilizado
O escopo define a estruturação formal do arquivamento do estado mutável de uma variável do código-fonte:
`<atribuicao> ::= ID "<-" <expressao>`

## 2. Como Funciona a Implementação
A validação de `parse_atribuicao()` ocorre ligando as peças do motor previamente constituído no Nível 4. Toda vez que o Parser topa com uma flag `TOK_ID` sem palavras reservadas o acompanhando (ex: a linha inicia com `contador`), essa rotina entra em ação.
Seu corpo obriga em $O(1)$ a presença obrigatória do símbolo do EBNF: Seta de apontamento `<-` pelo `esperar(TOK_ATRIB)`. 
Por fim, basta o LL(1) chamar a cascata do `parse_expressao()` que fará toda a mágica algorítmica ou relacional pela direita pra ele!
