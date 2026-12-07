#include "player.h"
#include "pilha.h"
#include "fila.h"
#include <stddef.h>
#include <stdlib.h>

struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
    t_fila *fila;
};

t_player *player_criar(void) {
    t_player *p = (t_player *) malloc(sizeof(t_player));
    if (p == NULL) {
        return NULL;
    }

    p->atual = NULL;
    p->historico = pilha_criar();
    if (p->historico == NULL) {
        free(p);
        return NULL;
    }

    p->avanco = pilha_criar();
    if (p->avanco == NULL) {
        pilha_destruir(p->historico, NULL);
        free(p);
        return NULL;
    }

    p->fila = fila_criar();
    if (p->fila == NULL) {
        pilha_destruir(p->avanco, NULL);
        pilha_destruir(p->historico, NULL);
        free(p);
        return NULL;
    }

    return p;
}

static void esvaziar(t_pilha *pilha) {
    while (pilha_desempilhar(pilha) != NULL) {
    }
}

static int transferir(t_player *p, t_pilha *origem, t_pilha *destino) {
    t_musica *proxima = (t_musica *) pilha_topo(origem);
    if (proxima == NULL) {
        return 0;
    }

    if (!pilha_empilhar(destino, p->atual)) {
        return 0;
    }

    pilha_desempilhar(origem);
    p->atual = proxima;
    return 1;
}

int player_reproduzir(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) {
        return 0;
    }

    if (p->atual == m) {
        return 1;
    }

    if (p->atual != NULL) {
        if (!pilha_empilhar(p->historico, p->atual)) {
            return 0;
        }
    }

    p->atual = m;
    esvaziar(p->avanco);
    return 1;
}

int player_anterior(t_player *p) {
    if (p == NULL) {
        return 0;
    }

    return transferir(p, p->historico, p->avanco);
}

int player_avancar(t_player *p) {
    if (p == NULL) {
        return 0;
    }

    return transferir(p, p->avanco, p->historico);
}

t_musica *player_atual(const t_player *p) {
    if (p == NULL) {
        return NULL;
    }

    return p->atual;
}

void player_destruir(t_player *p) {
    if (p == NULL) {
        return;
    }

    fila_destruir(p->fila, NULL);
    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    free(p);
}

/* Enfileira a referencia m (nao nula) no fim da fila. Nao altera atual nem pilhas. */
int player_enfileirar(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) {
        return 0;
    }

    return fila_enfileirar(p->fila, m);
}

/* Consulta a frente da fila sem retirar. */
t_musica *player_proxima(const t_player *p) {
    if (p == NULL) {
        return NULL;
    }

    return (t_musica *) fila_frente(p->fila);
}

int player_proximo(t_player *p) {
    if (p == NULL) {
        return 0;
    }

    t_musica *m = (t_musica *) fila_frente(p->fila);
    if (m == NULL) {
        return 0;
    }

    if (!player_reproduzir(p, m)) {
        return 0;
    }

    fila_desenfileirar(p->fila);
    return 1;
}
