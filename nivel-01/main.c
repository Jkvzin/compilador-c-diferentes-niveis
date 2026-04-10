#include <stdio.h>
#include "scanner.h"
#include "parser.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Uso: %s <arquivo.simples>\n", argv[0]);
        return 1;
    }

    initScanner(argv[1]);
    proximo_token(); 
    
    parse_programa();
    
    if (token_atual.type != TOK_EOF) {
        printf("ERRO linha %d: lixo no final do arquivo, encontrado '%s'\n",
               token_atual.line, token_atual.lexeme);
        closeScanner();
        return 1;
    }

    printf("SUCESSO: Analise sintatica de Nivel 1 concluida com sucesso.\n");
    
    closeScanner();
    return 0;
}
