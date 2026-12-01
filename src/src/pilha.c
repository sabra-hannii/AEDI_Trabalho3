#include "pilha.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

struct pilha { t_lse *lista; };

/*
 * Pilha LIFO por composicao: o topo e o inicio da lista.
 * Toda operacao delega para lse_*; nao ha encadeamento proprio.
 * A pilha nao copia cargas. Use cargas nao nulas (NULL e ambiguo com vazio).
 */

/* Cria pilha vazia. Retorna NULL em falha, sem deixar alocacao parcial. */
t_pilha *pilha_criar(void) {
    t_pilha *p = (t_pilha *) malloc(sizeof(t_pilha));
    if (p == NULL) {
        return NULL;
    }

    p->lista = lse_criar();
    if (p->lista == NULL) {
        free(p);
        return NULL;
    }

    return p;
}

/* Empilha no topo. 1 em sucesso; 0 se pilha NULL ou falha (pilha inalterada). O(1). */
int pilha_empilhar(t_pilha *p, void *c) {
    if (p == NULL) {
        return 0;
    }

    return lse_inserir_inicio(p->lista, c);
}

/* Remove e devolve a carga do topo (sem liberá-la). NULL se vazia/invalida. O(1). */
void *pilha_desempilhar(t_pilha *p) {
    if (p == NULL) {
        return NULL;
    }

    return lse_remover_inicio(p->lista);
}

/* Consulta o topo sem remover. NULL se vazia/invalida. O(1). */
void *pilha_topo(const t_pilha *p) {
    if (p == NULL) {
        return NULL;
    }

    return lse_primeiro(p->lista);
}

/*
 * Destroi a pilha. Callback NULL: libera so nos e a pilha (cargas emprestadas).
 * Callback nao NULL: libera tambem cada carga restante. NULL: sem efeito. O(n).
 */
void pilha_destruir(t_pilha *p, void (*d)(void *)) {
    if (p == NULL) {
        return;
    }

    lse_destruir(p->lista, d);
    free(p);
}