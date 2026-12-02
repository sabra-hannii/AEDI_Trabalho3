/* Testes incrementais M05 — não acessar campos privados de t_lse/t_elem. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct { int id; const char *titulo; } musica_t;
static int comparar_musica(const void *a, const void *b) {
    int x = ((const musica_t *)a)->id, y = ((const musica_t *)b)->id;
    return (x > y) - (x < y);
}


static void teste_vazia_inicio_meio_fim(void) {
    int v10 = 10, v20 = 20, v25 = 25, v30 = 30;
    t_lse *l = lse_criar(); assert(l);

    /* lista vazia */
    assert(lse_inserir_ordenado(l, &v20, comparar_int) == 1);
    assert(lse_tamanho(l) == 1);
    assert(lse_primeiro(l) == &v20);

    /* início: menor que todos */
    assert(lse_inserir_ordenado(l, &v10, comparar_int) == 1);
    assert(lse_tamanho(l) == 2);
    assert(lse_primeiro(l) == &v10);

    /* fim: maior que todos */
    assert(lse_inserir_ordenado(l, &v30, comparar_int) == 1);
    assert(lse_tamanho(l) == 3);
    assert(lse_primeiro(l) == &v10);

    /* meio: entre 20 e 30 */
    assert(lse_inserir_ordenado(l, &v25, comparar_int) == 1);
    assert(lse_tamanho(l) == 4);
    assert(lse_primeiro(l) == &v10);

    /* a lista está ordenada: 10, 20, 25, 30 (esvaziando do início) */
    assert(lse_remover_inicio(l) == &v10);
    assert(lse_remover_inicio(l) == &v20);
    assert(lse_remover_inicio(l) == &v25);
    assert(lse_remover_inicio(l) == &v30);
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);

    lse_destruir(l,NULL);
}

static void teste_duplicados_estaveis(void) {
    musica_t a={10,"primeira"}, b={10,"segunda"}, c={5,"menor"}, d={10,"terceira"};
    t_lse *l=lse_criar(); assert(l);

    /* empate: o novo entra DEPOIS do que já existe com a mesma chave */
    assert(lse_inserir_ordenado(l, &a, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_musica) == 1);
    assert(lse_tamanho(l) == 2);
    assert(lse_primeiro(l) == &a);

    /* chave menor vai para o início, sem desfazer a ordem dos iguais */
    assert(lse_inserir_ordenado(l, &c, comparar_musica) == 1);
    assert(lse_tamanho(l) == 3);
    assert(lse_primeiro(l) == &c);

    /* terceiro empate: entra depois de a e b */
    assert(lse_inserir_ordenado(l, &d, comparar_musica) == 1);
    assert(lse_tamanho(l) == 4);

    /* ordem final: c (5), a, b, d (10, na ordem de chegada) */
    assert(lse_remover_inicio(l) == &c);
    assert(lse_remover_inicio(l) == &a);
    assert(lse_remover_inicio(l) == &b);
    assert(lse_remover_inicio(l) == &d);
    assert(lse_tamanho(l) == 0);

    lse_destruir(l,NULL);
}

static void teste_invalido_e_reinsercao(void) {
    int x = 1, y = 2, z = 3;

    /* argumentos inválidos */
    assert(lse_inserir_ordenado(NULL, &x, comparar_int) == 0);

    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &x, NULL) == 0);    /* comparador NULL */
    assert(lse_tamanho(l) == 0);                       /* lista não mudou */
    assert(lse_primeiro(l) == NULL);

    /* falha em lista não vazia também não altera a lista */
    assert(lse_inserir_ordenado(l, &y, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &x, NULL) == 0);
    assert(lse_tamanho(l) == 1);
    assert(lse_primeiro(l) == &y);

    /* esvazia por completo e reinsere */
    assert(lse_remover_inicio(l) == &y);
    assert(lse_tamanho(l) == 0);
    assert(lse_inserir_ordenado(l, &z, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &x, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &y, comparar_int) == 1);
    assert(lse_tamanho(l) == 3);

    /* ordem: 1, 2, 3 */
    assert(lse_remover_inicio(l) == &x);
    assert(lse_remover_inicio(l) == &y);
    assert(lse_remover_inicio(l) == &z);
    assert(lse_remover_inicio(l) == NULL);

    lse_destruir(l, NULL);
}

int main(void) {
    teste_vazia_inicio_meio_fim();
    teste_duplicados_estaveis();
    teste_invalido_e_reinsercao();
    puts("M05: todos os testes passaram.");
    return 0;
}