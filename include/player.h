#ifndef PLAYER_H
#define PLAYER_H

#include "musica.h"

/* Controlador de navegacao: representacao opaca, definida em player.c. */
typedef struct player t_player;

/* Cria controlador sem musica atual e com historico/avanco vazios. NULL em falha. */
t_player *player_criar(void);

/* Seleciona m. Empilha a atual no historico (se houver e for diferente) e esvazia
 * o avanco. Mesma referencia: sucesso sem alteracao. 1 sucesso; 0 erro (p ou m NULL,
 * falha de alocacao, estado preservado). */
int player_reproduzir(t_player *p, t_musica *m);

/* Volta uma musica. 0 se p NULL ou historico vazio (sem alteracao); senao 1. */
int player_anterior(t_player *p);

/* Avanca uma musica (simetrico a player_anterior). 0 se p NULL ou avanco vazio. */
int player_avancar(t_player *p);

/* Musica atual ou NULL (sem musica / p NULL). */
t_musica *player_atual(const t_player *p);

/* Libera as pilhas e o controlador, nunca as musicas. Aceita NULL. */
void player_destruir(t_player *p);

int player_enfileirar(t_player *p, t_musica *m);

t_musica *player_proxima(const t_player *p);

int player_proximo(t_player *p);

#endif