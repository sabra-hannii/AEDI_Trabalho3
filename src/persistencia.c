#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "persistencia.h"
#include "musica.h"

#define MAX_TEXTO 79          /* bytes uteis de titulo/artista */
#define TAM_LINHA 256         /* limite de bytes de uma linha (sem LF) */

/* ---------- validacao de campos (compartilhada) ---------- */

/* Texto valido: 1..79 bytes, sem ';', CR, LF (NUL ja encerra a string). */
static int texto_valido(const char *s) {
    size_t n = strlen(s);
    if (n < 1 || n > MAX_TEXTO) return 0;
    for (size_t i = 0; i < n; i++)
        if (s[i] == ';' || s[i] == '\r' || s[i] == '\n') return 0;
    return 1;
}

static int musica_valida(const t_musica *m) {
    if (m == NULL) return 0;
    /* titulo[]/artista[] tem 80 bytes: garante terminador dentro do vetor */
    if (memchr(m->titulo, '\0', sizeof m->titulo) == NULL) return 0;
    if (memchr(m->artista, '\0', sizeof m->artista) == NULL) return 0;
    return texto_valido(m->titulo) && texto_valido(m->artista) && m->duracao >= 0;
}

/* Inteiro decimal: sinal opcional + digitos, consumo integral, faixa de int. */
static int parse_int(const char *s, int *out) {
    if (*s == '\0') return 0;
    const char *p = s;
    if (*p == '+' || *p == '-') p++;
    if (*p == '\0') return 0;
    for (const char *q = p; *q; q++)
        if (*q < '0' || *q > '9') return 0;
    errno = 0;
    char *fim;
    long v = strtol(s, &fim, 10);
    if (errno == ERANGE || *fim != '\0' || v < INT_MIN || v > INT_MAX) return 0;
    *out = (int) v;
    return 1;
}

/* ---------- Etapa A: salvar ---------- */

/* Contexto privado temporario (nao reentrante / nao thread-safe), pois o
 * callback de lse_percorrer recebe somente a carga. */
static struct {
    FILE *arq;
    int erro;
    int invalido;
} ctx;

static void cb_validar(void *carga) {
    if (!musica_valida((const t_musica *) carga)) ctx.invalido = 1;
}

static void cb_gravar(void *carga) {
    if (ctx.erro) return;
    const t_musica *m = carga;
    if (fprintf(ctx.arq, "%d;%s;%s;%d\n", m->id, m->titulo, m->artista, m->duracao) < 0)
        ctx.erro = 1;
}

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') return 0;

    /* 1) valida tudo antes de tocar no arquivo */
    ctx.arq = NULL; ctx.erro = 0; ctx.invalido = 0;
    lse_percorrer(biblioteca, cb_validar);
    if (ctx.invalido) return 0;

    /* 2) grava */
    FILE *f = fopen(caminho, "w");
    if (f == NULL) return 0;
    ctx.arq = f; ctx.erro = 0; ctx.invalido = 0;
    lse_percorrer(biblioteca, cb_gravar);
    int erro = ctx.erro;
    ctx.arq = NULL;

    if (fclose(f) != 0) erro = 1;
    return erro ? 0 : 1;
}

/* ---------- Etapa B: carregar ---------- */

/* Le uma linha com fgetc. Retorna: 1 = linha lida (buf terminado em '\0'),
 * 0 = EOF sem nenhum byte, -1 = erro (linha longa, NUL embutido, ferror). */
static int ler_linha(FILE *f, char *buf, size_t cap) {
    size_t n = 0;
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') { buf[n] = '\0'; goto fim; }
        if (c == '\0') return -1;
        if (n + 1 >= cap) return -1;          /* excesso de bytes */
        buf[n++] = (char) c;
    }
    if (ferror(f)) return -1;
    if (n == 0) return 0;                      /* EOF limpo */
    buf[n] = '\0';
fim:
    if (n > 0 && buf[n - 1] == '\r') buf[--n] = '\0';   /* CRLF */
    return 1;
}

/* Separa "id;titulo;artista;duracao" in-place; exige exatamente 4 campos. */
static int separar(char *linha, char *campos[4]) {
    int k = 0;
    campos[k++] = linha;
    for (char *p = linha; *p; p++) {
        if (*p == ';') {
            if (k == 4) return 0;              /* campo extra */
            *p = '\0';
            campos[k++] = p + 1;
        }
    }
    return k == 4;
}

static t_lse *falhar(t_lse *l, FILE *f) {
    if (f) fclose(f);
    if (l) lse_destruir(l, musica_destruir);
    return NULL;
}

t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') return NULL;

    FILE *f = fopen(caminho, "r");
    if (f == NULL) return NULL;

    t_lse *lista = lse_criar();
    if (lista == NULL) return falhar(NULL, f);

    char linha[TAM_LINHA];
    int r;
    while ((r = ler_linha(f, linha, sizeof linha)) == 1) {
        char *c[4];
        int id, dur;
        if (!separar(linha, c)) return falhar(lista, f);
        if (!parse_int(c[0], &id) || !parse_int(c[3], &dur) || dur < 0)
            return falhar(lista, f);
        if (!texto_valido(c[1]) || !texto_valido(c[2])) return falhar(lista, f);

        t_musica *m = musica_criar(id, c[1], c[2], dur);
        if (m == NULL) return falhar(lista, f);
        if (!lse_inserir_fim(lista, m)) {
            musica_destruir(m);                /* ainda nao inserida */
            return falhar(lista, f);
        }
    }
    if (r < 0 || ferror(f)) return falhar(lista, f);
    if (fclose(f) != 0) return falhar(lista, NULL);
    return lista;
}
