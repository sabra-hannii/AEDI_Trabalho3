/* Teste proprio da M10: limites do formato, round-trip e preservacao de arquivo. */
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "musica.h"
#include "lse.h"
#include "persistencia.h"
#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif
#define ARQ "build/m10_proprio.txt"

static void escrever(const char *s) {
    FILE *f = fopen(ARQ, "wb"); assert(f);
    assert(fputs(s, f) >= 0); assert(fclose(f) == 0);
}
static void texto(char *dst, size_t n, char c) { memset(dst, c, n); dst[n] = '\0'; }

static int contar;
static void visitar(void *v) { assert(v); contar++; }

static t_lse *carregar_str(const char *s) { escrever(s); return biblioteca_carregar(ARQ); }

int main(void) {
    char t79[80], t80[81], linha[400];

    /* Limites de texto: 79 bytes valido, 80 invalido, 1 byte valido */
    texto(t79, 79, 'a'); texto(t80, 80, 'a');
    snprintf(linha, sizeof linha, "1;%s;%s;10\n", t79, t79);
    t_lse *r = carregar_str(linha); assert(r && lse_tamanho(r) == 1);
    t_musica *m = lse_primeiro(r); assert(strlen(m->titulo) == 79 && strlen(m->artista) == 79);
    lse_destruir(r, musica_destruir);
    snprintf(linha, sizeof linha, "1;%s;B;10\n", t80); assert(!carregar_str(linha));
    snprintf(linha, sizeof linha, "1;B;%s;10\n", t80); assert(!carregar_str(linha));
    assert((r = carregar_str("1;A;B;0\n")) && lse_tamanho(r) == 1); lse_destruir(r, musica_destruir);

    /* Limites de int e sinal */
    r = carregar_str("-5;A;B;2147483647\n2147483647;A;B;0\n-2147483648;A;B;1\n+7;A;B;+3\n");
    assert(r && lse_tamanho(r) == 4);
    m = lse_primeiro(r); assert(m->id == -5 && m->duracao == INT_MAX);
    lse_destruir(r, musica_destruir);
    assert(!carregar_str("2147483648;A;B;1\n"));
    assert(!carregar_str("-2147483649;A;B;1\n"));
    assert(!carregar_str("1;A;B;2147483648\n"));
    assert(!carregar_str("1;A;B;-0x\n"));
    assert(!carregar_str(" 1;A;B;1\n"));
    assert(!carregar_str("1;A;B; 1\n"));
    assert(!carregar_str("1;A;B;\n"));
    assert(!carregar_str("1;A;B;+\n"));
    assert(!carregar_str(";A;B;1\n"));
    assert(!carregar_str("1;A;;1\n"));

    /* Estrutura: so '\n', CR solto, linha em branco, falha no meio libera parcial */
    assert(!carregar_str("\n"));
    assert(!carregar_str("1;A;B;1\r\r\n"));
    assert(!carregar_str("1;A;B;1\n2;C;D;2\n;\n3;E;F;3\n"));
    assert(!carregar_str(""  "1;A;B;1\n2;C;D;2\n3;E;F\n"));
    r = carregar_str("1;A;B;1\n"); assert(r && lse_tamanho(r) == 1); lse_destruir(r, musica_destruir);
    r = carregar_str(""); assert(r && lse_tamanho(r) == 0); lse_destruir(r, musica_destruir);

    /* Linha no limite do buffer: 255 bytes validos aceitos? (titulo/artista <= 79 => max ~176) */
    assert(!carregar_str("1;A;B;1;"));
    assert(!biblioteca_carregar(""));
    assert(!biblioteca_carregar("build/nao_existe/x.txt"));

    /* Salvar: registro invalido (carga NULL, duracao negativa) preserva arquivo */
    t_lse *l = lse_criar(); assert(l);
    m = musica_criar(1, "A", "B", -1); assert(m && lse_inserir_fim(l, m));
    escrever("antigo\n"); assert(!biblioteca_salvar(l, ARQ));
    FILE *f = fopen(ARQ, "r"); assert(f); assert(fgets(linha, sizeof linha, f) && strcmp(linha, "antigo\n") == 0); assert(fclose(f) == 0);
    lse_destruir(l, musica_destruir);

    l = lse_criar(); assert(l && lse_inserir_fim(l, NULL));
    assert(!biblioteca_salvar(l, ARQ)); lse_destruir(l, NULL);

    /* Caminho invalido */
    l = lse_criar(); assert(l);
    assert(!biblioteca_salvar(l, "")); assert(!biblioteca_salvar(l, "build/nao_existe/x.txt"));

    /* Round-trip: ordem, duplicatas, ids negativos; salvar nao altera a lista */
    int ids[] = {7, -1, 7, 0, INT_MIN, INT_MAX};
    for (int j = 0; j < 6; j++) {
        m = musica_criar(ids[j], "Titulo com espaco", "Artista, acentos: caf\xc3\xa9", j * 30);
        assert(m && lse_inserir_fim(l, m));
    }
    assert(biblioteca_salvar(l, ARQ) == 1);
    assert(lse_tamanho(l) == 6);
    r = biblioteca_carregar(ARQ); assert(r && lse_tamanho(r) == 6);
    contar = 0; lse_percorrer(r, visitar); assert(contar == 6);
    t_musica *a = lse_primeiro(l), *b = lse_primeiro(r);
    assert(a != b && a->id == b->id);           /* cargas distintas: copia independente */
    assert(strcmp(b->artista, "Artista, acentos: caf\xc3\xa9") == 0);
    assert(biblioteca_salvar(r, ARQ) == 1);      /* regravar a carregada e recarregar */
    t_lse *r2 = biblioteca_carregar(ARQ); assert(r2 && lse_tamanho(r2) == 6);
    lse_destruir(r2, musica_destruir); lse_destruir(r, musica_destruir);
    lse_destruir(l, musica_destruir);
    assert(remove(ARQ) == 0);

    puts("M10 (teste proprio): todos os testes passaram.");
    return 0;
}
