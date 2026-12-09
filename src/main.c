#include <stdio.h>
#include <string.h>
#include "miniplayer.h"

/* Uso: miniplayer [--roteiro]
 *   --roteiro: ecoa cada comando lido e mostra o menu uma unica vez; util
 *              ao redirecionar um arquivo de comandos (./miniplayer --roteiro < roteiro.txt). */
int main(int argc, char **argv) {
    int modo_roteiro = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--roteiro") == 0) {
            modo_roteiro = 1;
        } else {
            fprintf(stderr, "Uso: %s [--roteiro]\n", argv[0]);
            return 2;
        }
    }

    miniplayer_exibir_apresentacao();
    return miniplayer_executar_ex(stdin, stdout, modo_roteiro);
}