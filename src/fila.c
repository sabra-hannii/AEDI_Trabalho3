#include "fila.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

struct fila { t_lse *lista; };

t_fila *fila_criar(void) {
    t_fila *f = (t_fila *) malloc(sizeof(t_fila));
    if (f == NULL) {
        return NULL;
    }

    f->lista = lse_criar();
    if (f->lista == NULL) {
        free(f);
        return NULL;
    }

    return f;
}

int fila_enfileirar(t_fila *f, void *c) {
    if (f == NULL) {
        return 0;
    }

    return lse_inserir_fim(f->lista, c);
}

void *fila_desenfileirar(t_fila *f) {
    if (f == NULL) {
        return NULL;
    }

    return lse_remover_inicio(f->lista);
}

void *fila_frente(const t_fila *f) {
    if (f == NULL) {
        return NULL;
    }

    return lse_primeiro(f->lista);
}

void fila_destruir(t_fila *f, void (*d)(void *)) {
    if (f == NULL) {
        return;
    }

    lse_destruir(f->lista, d);
    free(f);
}