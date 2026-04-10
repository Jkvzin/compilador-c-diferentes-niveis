# Nível 06: Estruturas Condicionais (SE)

## 1. PRD Utilizado
Este fragmento do Parser lida com o suporte inicial das estruturas de ramificação de escopo. Gramaticalmente o componente da oposição booleana ("senão") é documentado no EBNF como bloco isolado e opcional (array de regras).
`<cmd_se> ::= "se" <expressao> "entao" <comandos> [ "senao" <comandos> ] "fimse"`

## 2. Como Funciona a Implementação
O **`parse_cmd_se()`** demonstra uma união incrivelmente limpa do parser. A condicional checa a expressão e logo obriga a palavra de ramificação `esperar(TOK_ENTAO)`, consumindo tudo através de um `parse_comandos()`.
Para materializar a opcionalidade do `[senao]` estrito, empregamos a verificação visual limpa com `if (token_atual.type == TOK_SENAO)`. 
Se a branch booleana falhar (token for outro que não senao), o "desvio" simplesmente ignora a re-leitura de um novo comando de repetição e invoca logo seu terminador nativo: `esperar(TOK_FIMSE)`. Isso demonstra plenitude sobre o entendimento da tolerância às falhas da tipagem!
