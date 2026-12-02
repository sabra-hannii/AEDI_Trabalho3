#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "musica.h"

static void copiar_texto(char *dest, const char *orig, size_t tam) {
    strncpy(dest, orig, tam - 1);
    dest[tam - 1] = '\0';
}

t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao) {
    if (titulo == NULL || artista == NULL) {
        return NULL;
    }

    t_musica *nova = (t_musica *) malloc(sizeof(t_musica));
    if (nova == NULL) {
        return NULL;
    }

    nova->id = id;
    copiar_texto(nova->titulo, titulo, sizeof nova->titulo);
    copiar_texto(nova->artista, artista, sizeof nova->artista);
    nova->duracao = duracao;

    return nova;
}
void musica_destruir(void *carga) {
    assert(carga != NULL);
    free(carga);
}