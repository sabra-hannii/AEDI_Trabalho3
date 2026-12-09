/* Teste proprio da M11: aplicacao integrada.
 * Cobre: validacao de cadastro (casos limite), id duplicado, posicao,
 * carga invalida preservando a sessao, ids duplicados vindos de arquivo,
 * e o menu textual dirigido por roteiro (entradas invalidas, EOF, linha
 * longa, CRLF e duas execucoes). Execute da raiz: make test_app */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "miniplayer.h"
#include "persistencia.h"

#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif

#define ARQ_OK "build/m11_app_ok.txt"
#define ARQ_RUIM "build/m11_app_ruim.txt"
#define ARQ_PARCIAL "build/m11_app_parcial.txt"
#define ARQ_DUP "build/m11_app_dup.txt"
#define ARQ_EXEC "build/m11_app_exec.txt"

static void escrever(const char *caminho, const char *conteudo) {
    FILE *f = fopen(caminho, "w");
    assert(f != NULL);
    assert(fputs(conteudo, f) >= 0);
    assert(fclose(f) == 0);
}

/* Roda o menu com 'roteiro' como entrada e devolve a saida em 'saida'. */
static int rodar(const char *roteiro, char *saida, size_t cap) {
    FILE *in = tmpfile();
    FILE *out = tmpfile();
    size_t n;
    int ret;

    assert(in != NULL && out != NULL);
    assert(fputs(roteiro, in) >= 0);
    rewind(in);

    ret = miniplayer_executar(in, out);

    rewind(out);
    n = fread(saida, 1, cap - 1, out);
    saida[n] = '\0';
    fclose(in);
    fclose(out);
    return ret;
}

static void contem(const char *saida, const char *trecho) {
    if (strstr(saida, trecho) == NULL) {
        fprintf(stderr, "FALTOU na saida: \"%s\"\n", trecho);
        assert(!"trecho esperado ausente");
    }
}

static void nao_contem(const char *saida, const char *trecho) {
    if (strstr(saida, trecho) != NULL) {
        fprintf(stderr, "NAO DEVIA aparecer: \"%s\"\n", trecho);
        assert(!"trecho inesperado presente");
    }
}

/* ------------------------------------------------------------------ */

static void teste_cadastro_limites(void) {
    char t79[80], t80[81];
    t_sessao *s = sessao_criar();

    assert(s && sessao_total(s) == 0 && !sessao_alterada(s));

    memset(t79, 'a', 79); t79[79] = '\0';
    memset(t80, 'a', 80); t80[80] = '\0';

    assert(sessao_cadastrar(s, 1, t79, "Art", 0) == SESSAO_OK);     /* limites validos */
    assert(sessao_alterada(s));
    assert(sessao_cadastrar(s, 2, "T", "A", 0) == SESSAO_OK);
    assert(sessao_cadastrar(s, -7, "T", "A", 1) == SESSAO_OK);      /* id negativo e int valido */

    assert(sessao_cadastrar(s, 3, t80, "Art", 1) == SESSAO_ERRO_ARGUMENTO);
    assert(sessao_cadastrar(s, 3, "T", t80, 1) == SESSAO_ERRO_ARGUMENTO);
    assert(sessao_cadastrar(s, 3, "", "Art", 1) == SESSAO_ERRO_ARGUMENTO);
    assert(sessao_cadastrar(s, 3, "T", "", 1) == SESSAO_ERRO_ARGUMENTO);
    assert(sessao_cadastrar(s, 3, "a;b", "Art", 1) == SESSAO_ERRO_ARGUMENTO);
    assert(sessao_cadastrar(s, 3, "T", "a\nb", 1) == SESSAO_ERRO_ARGUMENTO);
    assert(sessao_cadastrar(s, 3, "T", "Art", -1) == SESSAO_ERRO_ARGUMENTO);
    assert(sessao_cadastrar(s, 3, NULL, "Art", 1) == SESSAO_ERRO_ARGUMENTO);
    assert(sessao_cadastrar(NULL, 3, "T", "Art", 1) == SESSAO_ERRO_ARGUMENTO);

    assert(sessao_cadastrar(s, 1, "Outra", "Outro", 5) == SESSAO_ERRO_ID_DUPLICADO);
    assert(sessao_total(s) == 3);                                    /* nada entrou */

    assert(sessao_musica_na_posicao(s, 0) == NULL);
    assert(sessao_musica_na_posicao(s, -1) == NULL);
    assert(sessao_musica_na_posicao(s, 4) == NULL);
    assert(sessao_musica_na_posicao(s, 3)->id == -7);
    assert(sessao_musica_na_posicao(NULL, 1) == NULL);

    sessao_destruir(s);
    sessao_destruir(NULL);                                           /* aceita NULL */
}

static void teste_carga_invalida_preserva_sessao(void) {
    t_sessao *s = sessao_criar();
    t_musica *m1, *m2, *m3;
    t_player *p;

    assert(s);
    assert(sessao_cadastrar(s, 1, "A", "Art A", 10) == SESSAO_OK);
    assert(sessao_cadastrar(s, 2, "B", "Art B", 20) == SESSAO_OK);
    assert(sessao_cadastrar(s, 3, "C", "Art C", 30) == SESSAO_OK);
    m1 = sessao_musica_na_posicao(s, 1);
    m2 = sessao_musica_na_posicao(s, 2);
    m3 = sessao_musica_na_posicao(s, 3);

    p = sessao_player(s);
    assert(player_reproduzir(p, m1));
    assert(player_enfileirar(p, m2) && player_enfileirar(p, m3));

    escrever(ARQ_RUIM, "1;A;B;xx\n");                /* duracao nao numerica */
    escrever(ARQ_PARCIAL, "9;Ok;Ok;5\n10;Ruim;Ruim\n"); /* 2a linha com 3 campos */

    assert(!sessao_carregar(s, ARQ_RUIM));
    assert(!sessao_carregar(s, ARQ_PARCIAL));
    assert(!sessao_carregar(s, "build/nao_existe_m11.txt"));
    assert(!sessao_carregar(s, ""));
    assert(!sessao_carregar(s, NULL));
    assert(!sessao_carregar(NULL, ARQ_RUIM));

    /* tudo igual: mesmas musicas (mesmos ponteiros), mesmo player, mesma fila */
    assert(sessao_total(s) == 3);
    assert(sessao_musica_na_posicao(s, 1) == m1);
    assert(sessao_musica_na_posicao(s, 2) == m2);
    assert(sessao_musica_na_posicao(s, 3) == m3);
    assert(sessao_player(s) == p);
    assert(player_atual(p) == m1);
    assert(player_proxima(p) == m2);
    assert(player_proximo(p) && player_atual(p) == m2);
    assert(player_proximo(p) && player_atual(p) == m3);

    /* falha ao salvar tambem nao altera nada */
    assert(!sessao_salvar(s, "build/pasta_inexistente_m11/x.txt"));
    assert(sessao_total(s) == 3);

    sessao_destruir(s);
    remove(ARQ_RUIM);
    remove(ARQ_PARCIAL);
}

static void teste_ids_duplicados_vindos_de_arquivo(void) {
    t_sessao *s = sessao_criar();
    FILE *tmp = tmpfile();
    char buf[512];
    size_t n;

    assert(s && tmp);
    escrever(ARQ_DUP, "5;X;Y;1\n5;Z;W;2\n6;Q;R;3\n");

    assert(sessao_carregar(s, ARQ_DUP));            /* M10 preserva duplicatas */
    assert(sessao_total(s) == 3);
    assert(!sessao_alterada(s));

    assert(sessao_buscar_id(s, 5, tmp) == 2);       /* os dois aparecem */
    assert(sessao_buscar_id(s, 99, tmp) == 0);
    rewind(tmp);
    n = fread(buf, 1, sizeof buf - 1, tmp);
    buf[n] = '\0';
    contem(buf, "#1");                              /* posicao distingue as duas */
    contem(buf, "#2");
    nao_contem(buf, "#3");

    assert(strcmp(sessao_musica_na_posicao(s, 2)->titulo, "Z") == 0);

    /* a UI nao cria novas duplicatas, mesmo sobre dados carregados */
    assert(sessao_cadastrar(s, 5, "N", "N", 1) == SESSAO_ERRO_ID_DUPLICADO);
    assert(sessao_cadastrar(s, 6, "N", "N", 1) == SESSAO_ERRO_ID_DUPLICADO);
    assert(sessao_cadastrar(s, 7, "N", "N", 1) == SESSAO_OK);
    assert(sessao_total(s) == 4);

    /* salvar e recarregar mantem ordem e duplicatas */
    assert(sessao_salvar(s, ARQ_OK) && !sessao_alterada(s));
    assert(sessao_carregar(s, ARQ_OK) && sessao_total(s) == 4);
    assert(strcmp(sessao_musica_na_posicao(s, 1)->titulo, "X") == 0);
    assert(strcmp(sessao_musica_na_posicao(s, 2)->titulo, "Z") == 0);
    assert(sessao_musica_na_posicao(s, 4)->id == 7);

    fclose(tmp);
    sessao_destruir(s);
    remove(ARQ_DUP);
    remove(ARQ_OK);
}

static void teste_menu_entradas_invalidas(void) {
    static char saida[16384];
    char longa[400];
    char roteiro[1024];

    /* texto, opcao inexistente, estruturas vazias, cadastro invalido e duplicado */
    assert(rodar("abc\n99\n-1\n\n"
                 "2\n4\n6\n5\n7\n8\n9\n10\n3\n5\n"          /* tudo com biblioteca vazia */
                 "1\n1\nAlpha\nArt A\n10\n"                  /* ok */
                 "1\n1\nOutra\nArt X\n10\n"                  /* id duplicado */
                 "1\nzzz\n"                                  /* id invalido */
                 "1\n2\nBeta\nArt;B\n20\n"                   /* ';' no artista */
                 "1\n2\nBeta\nArt B\n-5\n"                   /* duracao negativa */
                 "1\n99999999999\n"                          /* estouro de int */
                 "4\n7\n4\n0\n4\nx\n"                        /* posicoes invalidas */
                 "0\n", saida, sizeof saida) == 0);
    contem(saida, "Entrada inválida");
    contem(saida, "Opção 99 inexistente");
    contem(saida, "Opção -1 inexistente");
    contem(saida, "Biblioteca vazia");
    contem(saida, "Nenhuma música em reprodução");
    contem(saida, "A fila está vazia");
    contem(saida, "Não há música anterior");
    contem(saida, "Não há música para avançar");
    contem(saida, "Nenhuma música com id 5");
    contem(saida, "Música cadastrada");
    contem(saida, "Já existe uma música com id 1");
    contem(saida, "Dados inválidos");
    contem(saida, "Não existe a posição 7");
    contem(saida, "Não existe a posição 0");
    contem(saida, "Aviso: havia cadastros não salvos");
    contem(saida, "Até logo!");

    /* linha maior que o buffer: descartada e o menu continua */
    memset(longa, 'x', sizeof longa - 1);
    longa[sizeof longa - 1] = '\0';
    snprintf(roteiro, sizeof roteiro, "%s\n2\n0\n", longa);
    assert(rodar(roteiro, saida, sizeof saida) == 0);
    contem(saida, "Entrada inválida");
    contem(saida, "Biblioteca vazia");              /* a opcao 2 seguinte foi lida */
    contem(saida, "Até logo!");

    /* CRLF no fim das linhas e ultima linha sem '\n' */
    assert(rodar("1\r\n1\r\nA\r\nB\r\n3\r\n2\r\n0", saida, sizeof saida) == 0);
    contem(saida, "#1");
    contem(saida, "[id 1] A — B (0:03)");
    contem(saida, "Até logo!");

    /* EOF no meio do cadastro e EOF logo no inicio: encerra sem travar */
    assert(rodar("1\n7\n", saida, sizeof saida) == 0);
    contem(saida, "Até logo!");
    assert(rodar("", saida, sizeof saida) == 0);
    contem(saida, "Até logo!");
}

static void teste_menu_cenario_e_duas_execucoes(void) {
    static char saida[16384];
    const char *pos;

    remove(ARQ_EXEC);

    /* Execucao 1: cenario A,B,C da M11 pelo menu, salvar. */
    assert(rodar("1\n1\nA\nArtista A\n10\n"
                 "1\n2\nB\nArtista B\n20\n"
                 "1\n3\nC\nArtista C\n30\n"
                 "4\n1\n"              /* toca A */
                 "6\n2\n6\n3\n"        /* enfileira B, C */
                 "7\n"                 /* proxima = B */
                 "8\n"                 /* proximo -> B */
                 "9\n"                 /* anterior -> A */
                 "7\n"                 /* proxima continua C... */
                 "10\n"                /* avancar -> B */
                 "9\n"                 /* anterior -> A */
                 "8\n"                 /* proximo -> C */
                 "10\n"                /* avancar falha */
                 "8\n"                 /* fila vazia */
                 "11\n" ARQ_EXEC "\n"
                 "0\n", saida, sizeof saida) == 0);
    contem(saida, "Próxima da fila: B");
    contem(saida, "◀ Voltou para: A");
    contem(saida, "▶ Avançou para: B");
    contem(saida, "Não há música para avançar");
    contem(saida, "A fila está vazia; nada foi alterado");
    contem(saida, "salva em 'build/m11_app_exec.txt' (3 música(s))");
    nao_contem(saida, "Aviso: havia cadastros não salvos");   /* salvou antes de sair */

    /* Execucao 2 (processo logico novo): recupera biblioteca, player vazio. */
    assert(rodar("12\n" ARQ_EXEC "\n"
                 "2\n"
                 "5\n"                 /* nada tocando: player novo */
                 "7\n"                 /* fila vazia */
                 "4\n3\n"              /* toca C */
                 "9\n"                 /* sem historico */
                 "0\n", saida, sizeof saida) == 0);
    contem(saida, "carregada de 'build/m11_app_exec.txt' (3 música(s))");
    contem(saida, "#1   [id 1] A — Artista A (0:10)");
    contem(saida, "#2   [id 2] B — Artista B (0:20)");
    contem(saida, "#3   [id 3] C — Artista C (0:30)");
    contem(saida, "Nenhuma música em reprodução");
    contem(saida, "A fila está vazia");
    contem(saida, "▶ Tocando (simulado): C");
    contem(saida, "Não há música anterior");

    /* Arquivo invalido pelo menu: sessao (musica atual e fila) intacta. */
    escrever(ARQ_RUIM, "1;A;B;xx\n");
    assert(rodar("12\n" ARQ_EXEC "\n"
                 "4\n1\n6\n2\n"        /* toca A, enfileira B */
                 "12\n" ARQ_RUIM "\n"  /* carga invalida */
                 "5\n7\n"
                 "12\nbuild/nao_existe_m11.txt\n"
                 "5\n"
                 "0\n", saida, sizeof saida) == 0);
    pos = strstr(saida, "Sessão preservada");
    assert(pos != NULL);
    contem(pos, "▶ Agora: A");
    contem(pos, "Próxima da fila: B");
    contem(pos, "build/nao_existe_m11.txt");

    remove(ARQ_RUIM);
    remove(ARQ_EXEC);
}

static int contar(const char *saida, const char *trecho) {
    int n = 0;
    for (const char *p = strstr(saida, trecho); p != NULL; p = strstr(p + 1, trecho)) {
        n++;
    }
    return n;
}

static void teste_modo_roteiro(void) {
    static char saida[16384];
    const char *roteiro = "1\n4\nTema\nBanda\n65\n2\n11\n\n0\n";
    FILE *in = tmpfile(), *out = tmpfile();
    size_t n;

    /* modo normal: menu repetido a cada passo, sem eco */
    assert(rodar(roteiro, saida, sizeof saida) == 0);
    assert(contar(saida, "===== MiniPlayer =====") == 4);
    nao_contem(saida, "Opção: 2\n");

    /* modo roteiro: eco dos comandos e menu uma unica vez */
    assert(in && out);
    fputs(roteiro, in);
    rewind(in);
    assert(miniplayer_executar_ex(in, out, 1) == 0);
    rewind(out);
    n = fread(saida, 1, sizeof saida - 1, out);
    saida[n] = '\0';
    fclose(in);
    fclose(out);

    assert(contar(saida, "===== MiniPlayer =====") == 1);
    contem(saida, "ID (inteiro): 4\n");
    contem(saida, "Título: Tema\n");
    contem(saida, "Duração em segundos: 65\n");
    contem(saida, "Opção: 2\n");
    contem(saida, "[id 4] Tema — Banda (1:05)");
    contem(saida, "Arquivo [biblioteca.txt]: \n");        /* ENTER = nome padrao, ecoado vazio */
    contem(saida, "Até logo!");
    remove("biblioteca.txt");                              /* criado pela opcao 11 com o nome padrao */
}

int main(void) {
    teste_modo_roteiro();
    teste_cadastro_limites();
    teste_carga_invalida_preserva_sessao();
    teste_ids_duplicados_vindos_de_arquivo();
    teste_menu_entradas_invalidas();
    teste_menu_cenario_e_duas_execucoes();
    puts("test_app_m11: OK");
    return 0;
}