#ifndef MINIPLAYER_H
#define MINIPLAYER_H

#include <stdio.h>
#include "lse.h"
#include "musica.h"
#include "player.h"

/* ------------------------------------------------------------------
 * M11 - Aplicacao integrada (biblioteca + player + persistencia).
 *
 * Nao cria TAD novo de dados: "sessao" apenas agrupa a biblioteca (LSE
 * de t_musica*) e o player, para que a troca de ambos (carregar arquivo)
 * seja feita de forma atomica e testavel.
 *
 * Propriedade de memoria:
 *   - a biblioteca POSSUI as musicas;
 *   - o player apenas EMPRESTA referencias (fila/historico/avanco);
 *   - destruir o player SEMPRE antes da biblioteca.
 *
 * Exclusao de musica NAO e oferecida (opcional na M11): o player nao
 * tem API para remover referencias da fila/historico, entao excluir
 * deixaria ponteiros pendentes.
 * ------------------------------------------------------------------ */

typedef struct sessao t_sessao;

typedef enum {
    SESSAO_OK = 0,
    SESSAO_ERRO_ARGUMENTO,     /* texto vazio/>79/com ';' CR LF, duracao < 0 */
    SESSAO_ERRO_ID_DUPLICADO,  /* ja existe musica com esse id */
    SESSAO_ERRO_MEMORIA
} t_sessao_status;

void miniplayer_exibir_apresentacao(void);

/* Cria sessao com biblioteca vazia e player vazio. NULL em falha. */
t_sessao *sessao_criar(void);

/* Destroi o player e depois a biblioteca (e as musicas). Aceita NULL. */
void sessao_destruir(t_sessao *s);

/* Cadastra no fim da biblioteca. Rejeita id repetido (a UI nunca cria
 * duplicatas; elas so podem vir de um arquivo carregado, pois o M10
 * preserva duplicatas). */
t_sessao_status sessao_cadastrar(t_sessao *s, int id, const char *titulo,
                                 const char *artista, int duracao);

int sessao_total(const t_sessao *s);

/* Musica na posicao 1-based da biblioteca, ou NULL. A posicao e a chave
 * que distingue ids duplicados. */
t_musica *sessao_musica_na_posicao(const t_sessao *s, int pos);

/* Lista a biblioteca em 'out' com a posicao de cada musica; retorna o
 * numero de linhas impressas. */
int sessao_listar(const t_sessao *s, FILE *out);

/* Lista as musicas com esse id (com suas posicoes); retorna quantas. */
int sessao_buscar_id(const t_sessao *s, int id, FILE *out);

/* 1 se ha cadastros nao salvos desde o ultimo salvar/carregar. */
int sessao_alterada(const t_sessao *s);

t_player *sessao_player(const t_sessao *s);

/* Grava a biblioteca no formato M10. 1 = ok, 0 = erro. */
int sessao_salvar(t_sessao *s, const char *caminho);

/* Carrega arquivo M10. Prepara nova biblioteca e novo player vazio ANTES
 * de trocar; so entao destroi os antigos (player primeiro). Em qualquer
 * falha retorna 0 e a sessao permanece intacta. Fila e historico nao sao
 * persistidos: apos carregar, o player e novo e vazio. */
int sessao_carregar(t_sessao *s, const char *caminho);

/* Laco do menu textual. Termina na opcao 0 ou em EOF (permite roteiro de
 * comandos por redirecionamento). Retorna 0 em sucesso, 1 se nao conseguiu
 * criar a sessao. */
int miniplayer_executar(FILE *in, FILE *out);

/* Igual a miniplayer_executar; com modo_roteiro != 0 cada linha lida e
 * repetida na saida (a entrada vem de arquivo e nao aparece na tela) e o
 * menu e mostrado so uma vez, deixando a demonstracao legivel. */
int miniplayer_executar_ex(FILE *in, FILE *out, int modo_roteiro);

#endif