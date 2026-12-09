#include "miniplayer.h"

#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "persistencia.h"

#define MAX_TEXTO 79              /* mesmo limite do formato M10 */
#define TAM_ENTRADA 256           /* bytes por linha lida do usuario */
#define ARQUIVO_PADRAO "biblioteca.txt"

/* ================================================================== */
/* Sessao: biblioteca + player                                        */
/* ================================================================== */

struct sessao {
    t_lse *biblioteca;            /* possui as musicas */
    t_player *player;             /* so referencia */
    int alterada;
};

void miniplayer_exibir_apresentacao(void) {
    puts("MiniPlayer — projeto progressivo ICC002");
    puts("Reprodução simulada (nenhum áudio é tocado).");
}

t_sessao *sessao_criar(void) {
    t_sessao *s = (t_sessao *) malloc(sizeof(t_sessao));
    if (s == NULL) {
        return NULL;
    }

    s->biblioteca = lse_criar();
    if (s->biblioteca == NULL) {
        free(s);
        return NULL;
    }

    s->player = player_criar();
    if (s->player == NULL) {
        lse_destruir(s->biblioteca, NULL);
        free(s);
        return NULL;
    }

    s->alterada = 0;
    return s;
}

void sessao_destruir(t_sessao *s) {
    if (s == NULL) {
        return;
    }

    /* O player guarda referencias para musicas da biblioteca: ele sai primeiro. */
    player_destruir(s->player);
    lse_destruir(s->biblioteca, musica_destruir);
    free(s);
}

static int texto_valido(const char *t) {
    size_t n;

    if (t == NULL) {
        return 0;
    }

    n = strlen(t);
    if (n < 1 || n > MAX_TEXTO) {
        return 0;
    }

    for (size_t i = 0; i < n; i++) {
        if (t[i] == ';' || t[i] == '\r' || t[i] == '\n') {
            return 0;
        }
    }
    return 1;
}

static int cmp_id(const void *carga, const void *chave) {
    const t_musica *m = (const t_musica *) carga;
    const int *id = (const int *) chave;

    return m->id == *id ? 0 : 1;
}

t_sessao_status sessao_cadastrar(t_sessao *s, int id, const char *titulo,
                                 const char *artista, int duracao) {
    t_musica *m;

    if (s == NULL || !texto_valido(titulo) || !texto_valido(artista) || duracao < 0) {
        return SESSAO_ERRO_ARGUMENTO;
    }

    if (lse_buscar(s->biblioteca, &id, cmp_id) != NULL) {
        return SESSAO_ERRO_ID_DUPLICADO;
    }

    m = musica_criar(id, titulo, artista, duracao);
    if (m == NULL) {
        return SESSAO_ERRO_MEMORIA;
    }

    if (!lse_inserir_fim(s->biblioteca, m)) {
        musica_destruir(m);       /* ainda nao entrou na lista */
        return SESSAO_ERRO_MEMORIA;
    }

    s->alterada = 1;
    return SESSAO_OK;
}

int sessao_total(const t_sessao *s) {
    return s == NULL ? 0 : lse_tamanho(s->biblioteca);
}

int sessao_alterada(const t_sessao *s) {
    return s != NULL && s->alterada;
}

t_player *sessao_player(const t_sessao *s) {
    return s == NULL ? NULL : s->player;
}

/* lse_percorrer so entrega a carga ao callback; por isso o contexto das
 * varreduras abaixo fica em variaveis estaticas (nao reentrante, como em
 * persistencia.c). */

static struct {
    int alvo;
    int atual;
    t_musica *achada;
} ctx_pos;

static void cb_posicao(void *carga) {
    ctx_pos.atual++;
    if (ctx_pos.atual == ctx_pos.alvo) {
        ctx_pos.achada = (t_musica *) carga;
    }
}

t_musica *sessao_musica_na_posicao(const t_sessao *s, int pos) {
    if (s == NULL || pos < 1) {
        return NULL;
    }

    ctx_pos.alvo = pos;
    ctx_pos.atual = 0;
    ctx_pos.achada = NULL;
    lse_percorrer(s->biblioteca, cb_posicao);
    return ctx_pos.achada;
}

static struct {
    FILE *out;
    int pos;
    int filtrar;
    int id;
    int impressas;
} ctx_lst;

static void cb_listar(void *carga) {
    const t_musica *m = (const t_musica *) carga;

    ctx_lst.pos++;
    if (ctx_lst.filtrar && m->id != ctx_lst.id) {
        return;
    }

    ctx_lst.impressas++;
    fprintf(ctx_lst.out, "  #%-3d [id %d] %s — %s (%d:%02d)\n",
            ctx_lst.pos, m->id, m->titulo, m->artista,
            m->duracao / 60, m->duracao % 60);
}

static int listar(const t_sessao *s, FILE *out, int filtrar, int id) {
    if (s == NULL || out == NULL) {
        return 0;
    }

    ctx_lst.out = out;
    ctx_lst.pos = 0;
    ctx_lst.filtrar = filtrar;
    ctx_lst.id = id;
    ctx_lst.impressas = 0;
    lse_percorrer(s->biblioteca, cb_listar);
    return ctx_lst.impressas;
}

int sessao_listar(const t_sessao *s, FILE *out) {
    return listar(s, out, 0, 0);
}

int sessao_buscar_id(const t_sessao *s, int id, FILE *out) {
    return listar(s, out, 1, id);
}

int sessao_salvar(t_sessao *s, const char *caminho) {
    if (s == NULL || !biblioteca_salvar(s->biblioteca, caminho)) {
        return 0;
    }

    s->alterada = 0;
    return 1;
}

int sessao_carregar(t_sessao *s, const char *caminho) {
    t_lse *nova;
    t_player *novo;

    if (s == NULL) {
        return 0;
    }

    /* 1) prepara TUDO o que e novo, sem tocar na sessao atual */
    nova = biblioteca_carregar(caminho);
    if (nova == NULL) {
        return 0;
    }

    novo = player_criar();
    if (novo == NULL) {
        lse_destruir(nova, musica_destruir);
        return 0;
    }

    /* 2) so agora substitui; player antes da biblioteca */
    player_destruir(s->player);
    lse_destruir(s->biblioteca, musica_destruir);
    s->player = novo;
    s->biblioteca = nova;
    s->alterada = 0;
    return 1;
}

/* ================================================================== */
/* Entrada de dados robusta                                           */
/* ================================================================== */

/* Modo roteiro (ver miniplayer_executar_ex). Estado de execucao do laco,
 * nao reentrante como os demais contextos estaticos deste arquivo. */
static int modo_roteiro_ativo;

/* Resultado das leituras: */
#define LEU_OK 1
#define LEU_EOF 0
#define LEU_INVALIDO (-1)

/* Le uma linha sem estourar o buffer. Linha maior que o buffer e
 * descartada ate o '\n' e reportada como invalida. */
static int ler_linha(FILE *in, char *buf, size_t cap) {
    size_t n;

    if (fgets(buf, (int) cap, in) == NULL) {
        return LEU_EOF;
    }

    n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[--n] = '\0';
    } else if (!feof(in)) {
        int c;
        while ((c = fgetc(in)) != EOF && c != '\n') {
        }
        return LEU_INVALIDO;
    }

    if (n > 0 && buf[n - 1] == '\r') {
        buf[n - 1] = '\0';
    }
    return LEU_OK;
}

/* No modo roteiro, mostra o que foi "digitado" (a entrada nao e um terminal). */
static void ecoar(FILE *out, int r, const char *buf) {
    if (!modo_roteiro_ativo || r == LEU_EOF) {
        return;
    }
    fputs(r == LEU_OK ? buf : "<linha longa demais>", out);
    fputc('\n', out);
}

static int pedir_texto(FILE *in, FILE *out, const char *rotulo, char *buf, size_t cap) {
    int r;

    fputs(rotulo, out);
    fflush(out);
    r = ler_linha(in, buf, cap);
    ecoar(out, r, buf);
    return r;
}

static int converter_int(const char *s, int *valor) {
    const char *p = s;
    char *fim;
    long v;

    if (*p == '+' || *p == '-') {
        p++;
    }
    if (*p == '\0') {
        return 0;
    }
    for (const char *q = p; *q; q++) {
        if (*q < '0' || *q > '9') {
            return 0;
        }
    }

    errno = 0;
    v = strtol(s, &fim, 10);
    if (errno == ERANGE || *fim != '\0' || v < INT_MIN || v > INT_MAX) {
        return 0;
    }

    *valor = (int) v;
    return 1;
}

static int pedir_inteiro(FILE *in, FILE *out, const char *rotulo, int *valor) {
    char buf[TAM_ENTRADA];
    int r = pedir_texto(in, out, rotulo, buf, sizeof buf);

    if (r != LEU_OK) {
        return r;
    }
    return converter_int(buf, valor) ? LEU_OK : LEU_INVALIDO;
}

/* ================================================================== */
/* Acoes do menu. Retornam 0 quando a entrada acabou (EOF), 1 caso    */
/* contrario, e nunca encerram o programa por entrada invalida.       */
/* ================================================================== */

static void entrada_invalida(FILE *out) {
    fputs("  ! Entrada inválida.\n", out);
}

static void mostrar_tocando(FILE *out, const char *prefixo, const t_musica *m) {
    fprintf(out, "  %s %s — %s (%d:%02d) [id %d]\n", prefixo, m->titulo, m->artista,
            m->duracao / 60, m->duracao % 60, m->id);
}

static int acao_cadastrar(t_sessao *s, FILE *in, FILE *out) {
    char titulo[TAM_ENTRADA];
    char artista[TAM_ENTRADA];
    int id, duracao, r;

    r = pedir_inteiro(in, out, "ID (inteiro): ", &id);
    if (r == LEU_EOF) return 0;
    if (r == LEU_INVALIDO) { entrada_invalida(out); return 1; }

    r = pedir_texto(in, out, "Título: ", titulo, sizeof titulo);
    if (r == LEU_EOF) return 0;
    if (r == LEU_INVALIDO) { entrada_invalida(out); return 1; }

    r = pedir_texto(in, out, "Artista: ", artista, sizeof artista);
    if (r == LEU_EOF) return 0;
    if (r == LEU_INVALIDO) { entrada_invalida(out); return 1; }

    r = pedir_inteiro(in, out, "Duração em segundos: ", &duracao);
    if (r == LEU_EOF) return 0;
    if (r == LEU_INVALIDO) { entrada_invalida(out); return 1; }

    switch (sessao_cadastrar(s, id, titulo, artista, duracao)) {
    case SESSAO_OK:
        fputs("  Música cadastrada.\n", out);
        break;
    case SESSAO_ERRO_ID_DUPLICADO:
        fprintf(out, "  ! Já existe uma música com id %d. Nada foi cadastrado.\n", id);
        break;
    case SESSAO_ERRO_ARGUMENTO:
        fprintf(out, "  ! Dados inválidos: título e artista com 1 a %d caracteres, sem ';',\n"
                     "    e duração >= 0.\n", MAX_TEXTO);
        break;
    default:
        fputs("  ! Memória insuficiente. Nada foi cadastrado.\n", out);
        break;
    }
    return 1;
}

static int acao_listar(t_sessao *s, FILE *out) {
    if (sessao_total(s) == 0) {
        fputs("  Biblioteca vazia.\n", out);
        return 1;
    }

    fprintf(out, "  Biblioteca (%d música(s)):\n", sessao_total(s));
    sessao_listar(s, out);
    return 1;
}

static int acao_buscar(t_sessao *s, FILE *in, FILE *out) {
    int id, achadas, r;

    r = pedir_inteiro(in, out, "ID a buscar: ", &id);
    if (r == LEU_EOF) return 0;
    if (r == LEU_INVALIDO) { entrada_invalida(out); return 1; }

    achadas = sessao_buscar_id(s, id, out);
    if (achadas == 0) {
        fprintf(out, "  Nenhuma música com id %d.\n", id);
    } else if (achadas > 1) {
        fputs("  Atenção: id repetido. Use o número da posição (#) para escolher.\n", out);
    }
    return 1;
}

/* Pede uma posicao e devolve a musica; NULL se invalida. *fim = 1 em EOF. */
static t_musica *escolher_musica(t_sessao *s, FILE *in, FILE *out, int *fim) {
    int pos, r;
    t_musica *m;

    *fim = 0;
    if (sessao_total(s) == 0) {
        fputs("  Biblioteca vazia. Cadastre ou carregue músicas primeiro.\n", out);
        return NULL;
    }

    r = pedir_inteiro(in, out, "Posição na biblioteca (#, veja a opção 2): ", &pos);
    if (r == LEU_EOF) { *fim = 1; return NULL; }
    if (r == LEU_INVALIDO) { entrada_invalida(out); return NULL; }

    m = sessao_musica_na_posicao(s, pos);
    if (m == NULL) {
        fprintf(out, "  ! Não existe a posição %d (válidas: 1 a %d).\n", pos, sessao_total(s));
    }
    return m;
}

static int acao_selecionar(t_sessao *s, FILE *in, FILE *out) {
    int fim;
    t_musica *m = escolher_musica(s, in, out, &fim);

    if (fim) return 0;
    if (m == NULL) return 1;

    if (player_reproduzir(sessao_player(s), m)) {
        mostrar_tocando(out, "▶ Tocando (simulado):", m);
    } else {
        fputs("  ! Não foi possível iniciar a reprodução.\n", out);
    }
    return 1;
}

static int acao_atual(t_sessao *s, FILE *out) {
    const t_musica *m = player_atual(sessao_player(s));

    if (m == NULL) {
        fputs("  Nenhuma música em reprodução.\n", out);
    } else {
        mostrar_tocando(out, "▶ Agora:", m);
    }
    return 1;
}

static int acao_enfileirar(t_sessao *s, FILE *in, FILE *out) {
    int fim;
    t_musica *m = escolher_musica(s, in, out, &fim);

    if (fim) return 0;
    if (m == NULL) return 1;

    if (player_enfileirar(sessao_player(s), m)) {
        fprintf(out, "  Enfileirada: %s — %s\n", m->titulo, m->artista);
    } else {
        fputs("  ! Não foi possível enfileirar (memória).\n", out);
    }
    return 1;
}

static int acao_proxima(t_sessao *s, FILE *out) {
    const t_musica *m = player_proxima(sessao_player(s));

    if (m == NULL) {
        fputs("  A fila está vazia.\n", out);
    } else {
        mostrar_tocando(out, "Próxima da fila:", m);
    }
    return 1;
}

static int acao_consumir(t_sessao *s, FILE *out) {
    t_player *p = sessao_player(s);

    if (player_proximo(p)) {
        mostrar_tocando(out, "▶ Tocando (simulado):", player_atual(p));
    } else {
        fputs("  A fila está vazia; nada foi alterado.\n", out);
    }
    return 1;
}

static int acao_anterior(t_sessao *s, FILE *out) {
    t_player *p = sessao_player(s);

    if (player_anterior(p)) {
        mostrar_tocando(out, "◀ Voltou para:", player_atual(p));
    } else {
        fputs("  Não há música anterior no histórico.\n", out);
    }
    return 1;
}

static int acao_avancar(t_sessao *s, FILE *out) {
    t_player *p = sessao_player(s);

    if (player_avancar(p)) {
        mostrar_tocando(out, "▶ Avançou para:", player_atual(p));
    } else {
        fputs("  Não há música para avançar.\n", out);
    }
    return 1;
}

/* Pede o nome do arquivo; vazio = padrao. */
static int pedir_arquivo(FILE *in, FILE *out, char *buf, size_t cap) {
    int r;

    fprintf(out, "Arquivo [%s]: ", ARQUIVO_PADRAO);
    fflush(out);
    r = ler_linha(in, buf, cap);
    ecoar(out, r, buf);
    if (r == LEU_OK && buf[0] == '\0') {
        strcpy(buf, ARQUIVO_PADRAO);
    }
    return r;
}

static int acao_salvar(t_sessao *s, FILE *in, FILE *out) {
    char caminho[TAM_ENTRADA];
    int r = pedir_arquivo(in, out, caminho, sizeof caminho);

    if (r == LEU_EOF) return 0;
    if (r == LEU_INVALIDO) { entrada_invalida(out); return 1; }

    if (sessao_salvar(s, caminho)) {
        fprintf(out, "  Biblioteca salva em '%s' (%d música(s)). Fila e histórico não são salvos.\n",
                caminho, sessao_total(s));
    } else {
        fprintf(out, "  ! Falha ao salvar em '%s'.\n", caminho);
    }
    return 1;
}

static int acao_carregar(t_sessao *s, FILE *in, FILE *out) {
    char caminho[TAM_ENTRADA];
    int r = pedir_arquivo(in, out, caminho, sizeof caminho);

    if (r == LEU_EOF) return 0;
    if (r == LEU_INVALIDO) { entrada_invalida(out); return 1; }

    if (sessao_carregar(s, caminho)) {
        fprintf(out, "  Biblioteca carregada de '%s' (%d música(s)). Player reiniciado (fila e histórico vazios).\n",
                caminho, sessao_total(s));
    } else {
        fprintf(out, "  ! Não foi possível carregar '%s' (ausente ou inválido). Sessão preservada.\n",
                caminho);
    }
    return 1;
}

static void mostrar_menu(FILE *out) {
    fputs("\n===== MiniPlayer =====\n"
          " Biblioteca               Player (simulado)\n"
          "  1 Cadastrar música       4 Selecionar/tocar música\n"
          "  2 Listar biblioteca      5 Música atual\n"
          "  3 Buscar por ID          6 Enfileirar música\n"
          "                           7 Ver próxima da fila\n"
          " Arquivo                   8 Tocar próxima (consome a fila)\n"
          " 11 Salvar biblioteca      9 Anterior\n"
          " 12 Carregar biblioteca   10 Avançar\n"
          "  0 Sair\n", out);
}

/* ================================================================== */
/* Laco principal                                                     */
/* ================================================================== */

int miniplayer_executar(FILE *in, FILE *out) {
    return miniplayer_executar_ex(in, out, 0);
}

int miniplayer_executar_ex(FILE *in, FILE *out, int modo_roteiro) {
    t_sessao *s;
    int continuar = 1;
    int primeira_vez = 1;

    if (in == NULL || out == NULL) {
        return 1;
    }

    s = sessao_criar();
    if (s == NULL) {
        fputs("Erro: memória insuficiente para iniciar a sessão.\n", out);
        return 1;
    }

    modo_roteiro_ativo = modo_roteiro != 0;

    while (continuar) {
        int op;
        int r;

        if (!modo_roteiro_ativo || primeira_vez) {
            mostrar_menu(out);
            primeira_vez = 0;
        }
        r = pedir_inteiro(in, out, "Opção: ", &op);
        if (r == LEU_EOF) {
            break;
        }
        if (r == LEU_INVALIDO) {
            entrada_invalida(out);
            continue;
        }

        switch (op) {
        case 0:  continuar = 0; break;
        case 1:  continuar = acao_cadastrar(s, in, out); break;
        case 2:  continuar = acao_listar(s, out); break;
        case 3:  continuar = acao_buscar(s, in, out); break;
        case 4:  continuar = acao_selecionar(s, in, out); break;
        case 5:  continuar = acao_atual(s, out); break;
        case 6:  continuar = acao_enfileirar(s, in, out); break;
        case 7:  continuar = acao_proxima(s, out); break;
        case 8:  continuar = acao_consumir(s, out); break;
        case 9:  continuar = acao_anterior(s, out); break;
        case 10: continuar = acao_avancar(s, out); break;
        case 11: continuar = acao_salvar(s, in, out); break;
        case 12: continuar = acao_carregar(s, in, out); break;
        default: fprintf(out, "  ! Opção %d inexistente.\n", op); break;
        }
    }

    if (sessao_alterada(s)) {
        fputs("\nAviso: havia cadastros não salvos; eles serão perdidos.\n", out);
    }
    fputs("\nAté logo!\n", out);

    sessao_destruir(s);
    modo_roteiro_ativo = 0;
    return 0;
}