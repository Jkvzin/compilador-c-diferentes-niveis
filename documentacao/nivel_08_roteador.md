# Nível 08: Roteamento LL(1) Final do Compilador

## 1. PRD Utilizado
Nível formalizado para concretizar toda a infraestrutura "Dispatcher" via: Roteador Unificado.

## 2. Como Funciona a Implementação
O **`parse_comando()`** amarra as pontas estabelecidas desde o Nivel 3.
Porque mapeamos essa ponte no topo com diretivas em *Switch*, executar a árvore acontece de modo linear. Avaliando de modo rigoroso qual palavra está adiante (`switch(token_atual.type`), evitamos varrer todas as regras do Parser tentando achar alguma que cruze aquele valor!
Se o código (source file base) apontar uma palavra ilegitima ou um identificador cruzado na área de execução algorítmica, o Interpretador irá cruzar inevitavelmente o terminal e cair no fallback (`default:`). Esse evento entra em colapso intencionalmente, jogando a exception em linha, mensagem de texto para guiar a leitura estrutural, e paralisando via `exit(1)` (Fail Safe Error Handling) para evitar a produção do que chamamos na linguagem C de vazamento (*Segmentation Faults*) vindos de chamadas fantasmas.
