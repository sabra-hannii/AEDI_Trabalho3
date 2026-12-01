#include "player.h"
#include "pilha.h"
#include <stddef.h>
#include <stdlib.h>

struct player {
    t_musica *atual;      /* referencia emprestada (biblioteca/chamador e dono) */
    t_pilha *historico;   /* musicas anteriores; topo = mais recente */
    t_pilha *avanco;      /* musicas "a frente" apos voltar */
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

    return p;
}

/* Esvazia a pilha sem liberar as musicas (referencias emprestadas). */
static void esvaziar(t_pilha *pilha) {
    while (pilha_desempilhar(pilha) != NULL) {
        /* apenas descarta as referencias */
    }
}

/*
 * Move a atual para 'destino' e recupera o topo de 'origem' como nova atual.
 * Consulta o topo antes de remover e so efetiva apos o empilhamento ter
 * sucesso; em falha o estado anterior permanece intacto. O(1).
 */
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
    esvaziar(p->avanco); /* O(k), k = tamanho do avanco */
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

    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    free(p);
}