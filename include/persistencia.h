#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include "lse.h"

/*
 * Persistencia textual da biblioteca (M10).
 *
 * Formato: uma musica por linha, na ordem da lista, com quatro campos
 * separados por ';':   id;titulo;artista;duracao
 * Titulo e artista: 1 a 79 bytes, sem ';', CR, LF ou NUL.
 * id e duracao: inteiros decimais no intervalo de int (duracao >= 0).
 * Arquivo de zero bytes representa biblioteca vazia.
 */

/* Grava a biblioteca em 'caminho'. A lista e as musicas nao sao modificadas.
 * Retorna 1 se todas as escritas e o fclose tiverem sucesso; 0 em erro
 * (argumento NULL, caminho vazio, registro invalido, erro de E/S).
 * Todos os registros sao validados ANTES de abrir o arquivo, entao um
 * registro invalido nao altera o arquivo existente. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);


t_lse *biblioteca_carregar(const char *caminho);

#endif
