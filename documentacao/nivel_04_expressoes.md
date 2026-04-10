# Nível 04: Motor de Precedência de Expressões

## 1. PRD Utilizado
Para avaliar lógica matemática de forma linear da esquerda pra direita, é vital que o Parser obedeça leis e operações (`2 + 3 * 4` precisa virar algo similar a `(2 + (3 * 4))`). A Backus-Naur Form (EBNF) para expressões dividia-se em camadas:
1. Expressão Logica (`E / OU / NAO`)
2. Expressão Relacional (`>, <, =, <>`)
3. Expressões Aditivas (`+, -`)
4. Expressões Multiplicativas (`*, div`)
5. Fator (`Identificadores, Números Isolados ou Expressões em Parênteses`)

## 2. Como Funciona a Implementação
Adotamos o formato *Recursive Descent Precedence Parsing*.
Diferente da abordagem de "pilha de operações" (Bottom-up como Shift-Reduce Algoritmo Shunting Yard), nós descemos as funções recursivas enfileirando restrições do mais fraco pro mais forte. Toda leitura de `parse_expressao()` no código desce magicamente a escadaria até `parse_fator()`. O fator "engole" um token simples. Em seguida, a função de multiplicação verifica se o vizinho dela possui uma tag `*` e caso sim, consome. No momento de re-empilhar a validação, a linguagem assume as lógicas de ordem correta intrínsecas a árvore recursiva de chamadas em `C`.
Se lermos parênteses literais `()`, o parser reseta o pipeline e chama o início da `parse_expressao()` recursivamente novamente.
