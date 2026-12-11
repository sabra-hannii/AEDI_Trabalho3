# Relatório de testes

Todos os testes abaixo foram executados. O único que falhou (T16a) foi corrigido e passou no reteste (T16b). Houve também falhas de compilação e de ligação nas missões M09 e M10, descritas em **Problemas encontrados e corrigidos**. Os comandos usados estão na seção **Memória**; a evidência final da M11 está em **Evidências M11**.

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | `musica_criar` | dados válidos (`1, "Teste", "Artista", 180`) | ponteiro não nulo; `id`, `titulo` e `duracao` corretos | conforme (`test_musica: OK`) | OK |
| T02 | M01 | `musica_destruir` | música criada em T01 | memória liberada sem erro | conforme | OK |
| T03 | M02 | `lse_criar` | chamada sem argumentos | ponteiro não nulo | conforme | OK |
| T04 | M02 | `lse_tamanho` | lista recém-criada | retorna 0 | conforme | OK |
| T05 | M02 | `lse_primeiro` | lista recém-criada | retorna `NULL` | conforme | OK |
| T06 | M02 | `lse_destruir` | lista vazia, sem callback | sem erro | conforme (`M02: teste de contrato passou.`) | OK |
| T10 | M03 | `lse_inserir_inicio` | 1 elemento em lista vazia | retorna 1; tamanho 1; `lse_primeiro` = elemento | conforme | OK |
| T11 | M03 | `lse_inserir_inicio` | inserir a, b, c | retorna 1 a cada inserção; tamanho 3; `lse_primeiro` = c | conforme | OK |
| T12 | M03 | `lse_percorrer` | lista vazia | callback nunca chamado | conforme | OK |
| T13 | M03 | `lse_percorrer` | lista com c, b, a | callback chamado 3 vezes, na ordem c, b, a (inversa à inserção) | conforme | OK |
| T14 | M03 | `lse_inserir_inicio`, `lse_primeiro` | cargas `int` e struct na mesma lista | ponteiros e valores corretos, ordem inversa à inserção | conforme | OK |
| T15 | M03 | `lse_destruir` | 3 cargas no heap + callback `destruir_int` | callback chamado exatamente 3 vezes | conforme | OK |
| T16a | M03 | `lse_destruir` | `destruir_carga == NULL`, cargas em variáveis locais | cargas intactas; sem falha | falha de segmentação: `destruir(atual->carga)` chamava um ponteiro de função nulo (ver Problemas, Erro 01) | FALHOU |
| T16b | M03 | `lse_destruir` | `destruir_carga == NULL`, cargas em variáveis locais (reteste após a correção `if (destruir != NULL)`) | cargas intactas; sem falha | conforme | OK |
| T17 | M03 | `lse_inserir_inicio` | `lista == NULL` | retorna 0 | conforme | OK |
| T20 | M04 | `lse_inserir_fim` | lista vazia e depois não vazia (a, b, c) | retorna 1; ordem a, b, c; tamanho 1, 2, 3 | conforme | OK |
| T21 | M04 | `lse_buscar` | chaves do primeiro, do meio e do último | devolve o próprio ponteiro da carga; lista inalterada | conforme | OK |
| T22 | M04 | `lse_buscar` | chave ausente | retorna `NULL`; lista inalterada | conforme | OK |
| T23 | M04 | `lse_remover` | remover do meio, do fim, do início e o único elemento | devolve a carga; ligações e tamanho corretos a cada passo; lista fica vazia | conforme | OK |
| T24 | M04 | `lse_remover` | chave inexistente / lista vazia | retorna `NULL`; tamanho inalterado | conforme | OK |
| T25 | M04 | `lse_remover_inicio` | lista vazia; depois 3 elementos (dois com valor 5) até esvaziar | `NULL` na lista vazia; depois devolve a, b, c nessa ordem; volta a ficar vazia | conforme | OK |
| T26 | M04 | `lse_buscar`, `lse_remover` | lista com chave duplicada (7, 9, 7) | atuam só na primeira ocorrência | conforme | OK |
| T27 | M04 | `lse_remover`, `lse_inserir_fim`, `lse_inserir_inicio` | esvaziar a lista e reinserir; remover a cauda e inserir no fim; misturar início e fim | encadeamento íntegro; ordem correta | conforme | OK |
| T28 | M04 | `lse_buscar`, `lse_remover` | `t_musica` comparada por `id` | devolvem a carga correta | conforme | OK |
| T29 | M04 | `lse_inserir_fim`, `lse_buscar`, `lse_remover`, `lse_remover_inicio` | lista `NULL`; lista vazia; comparador `NULL` | 0 ou `NULL`, sem acesso inválido; lista intacta | conforme | OK |
| T30 | M05 | `lse_inserir_ordenado` | `int` 20 em lista vazia | retorna 1; tamanho 1; `lse_primeiro` = 20 | conforme | OK |
| T31 | M05 | `lse_inserir_ordenado` | 10 em lista com 20 (menor que todos) | vai para o início; `lse_primeiro` = 10; tamanho 2 | conforme | OK |
| T32 | M05 | `lse_inserir_ordenado` | 30 em lista com 10, 20 (maior que todos) | vai para o fim; tamanho 3; primeiro continua 10 | conforme | OK |
| T33 | M05 | `lse_inserir_ordenado`, `lse_remover_inicio` | 25 entre 20 e 30; esvaziar a lista pelo início | tamanho 4; ordem final 10, 20, 25, 30 | conforme | OK |
| T34 | M05 | `lse_inserir_ordenado` | `musica_t` por `id`: 10 (primeira), 10 (segunda), 5, 10 (terceira) | ordem 5, primeira, segunda, terceira (empates estáveis, o novo entra depois dos iguais) | conforme | OK |
| T35 | M05 | `lse_inserir_ordenado` | `lista == NULL`; comparador `NULL` em lista vazia e em lista com 1 elemento | retorna 0; lista inalterada (tamanho e primeiro iguais) | conforme | OK |
| T36 | M05 | `lse_inserir_ordenado`, `lse_remover_inicio` | esvaziar por completo e reinserir 3, 1, 2 | tamanho 3; ordem 1, 2, 3; `lse_remover_inicio` devolve `NULL` ao fim | conforme | OK |
| T40 | M06 | `pilha_criar`, `pilha_topo`, `pilha_desempilhar` | pilha recém-criada | pilha não nula; topo `NULL`; desempilhar devolve `NULL` | conforme | OK |
| T41 | M06 | `pilha_empilhar` | empilhar a e b | retorna 1 nas duas; topo = b | conforme | OK |
| T42 | M06 | `pilha_topo` | duas consultas seguidas | ambas devolvem b; a pilha não é alterada | conforme | OK |
| T43 | M06 | `pilha_empilhar`, `pilha_desempilhar` | LIFO intercalado: desempilhar b, empilhar c, desempilhar até esvaziar | saem b, c, a nessa ordem; depois `NULL` | conforme | OK |
| T44 | M06 | `pilha_empilhar`, `pilha_topo` | reempilhar a depois de esvaziar | retorna 1; topo = a | conforme | OK |
| T45 | M06 | `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo` | duas pilhas com structs diferentes | operações em uma não afetam a outra | conforme | OK |
| T46 | M06 | `pilha_destruir` | 3 cargas no heap; desempilhar c e liberar manualmente; destruir com callback `liberar` | `*c` preservado após desempilhar; callback chamado 2 vezes (cargas restantes) | conforme | OK |
| T47 | M06 | `pilha_destruir` | pilha vazia com callback | callback não é chamado | conforme | OK |
| T48 | M06 | `pilha_empilhar`, `pilha_topo`, `pilha_desempilhar`, `pilha_destruir` | `pilha == NULL` | 0 / `NULL` / `NULL`; destruir não faz nada | conforme | OK |
| T49 | M06 | `pilha_empilhar`, `pilha_desempilhar` | `tests/test_pilha.c`: empilhar a, b; desempilhar até esvaziar | saem b, a; depois `NULL` (`test_pilha: OK`) | conforme | OK |
| T50 | M07 | `player_criar`, `player_atual`, `player_anterior`, `player_avancar` | controlador recém-criado | sem música atual; anterior e avançar retornam 0 | conforme | OK |
| T51 | M07 | `player_reproduzir`, `player_anterior` | primeira reprodução (A) | retorna 1; `NULL` não é empilhado: anterior retorna 0 | conforme | OK |
| T52 | M07 | `player_reproduzir`, `player_anterior` | reproduzir A, B, C e voltar três vezes | atual B, depois A; terceira volta retorna 0 e a atual continua A | conforme | OK |
| T53 | M07 | `player_avancar` | avançar a partir de A até o fim | atual B, depois C; novo avanço retorna 0 e a atual continua C | conforme | OK |
| T54 | M07 | `player_reproduzir` | reproduzir a mesma referência da atual (B, após voltar) | retorna 1 sem alteração; o avanço é preservado (avançar leva a C) | conforme | OK |
| T55 | M07 | `player_reproduzir`, `player_avancar`, `player_anterior` | ramificação: voltar e reproduzir D | atual D; avanço esvaziado (avançar retorna 0); depois volta para B e A | conforme | OK |
| T56 | M07 | `player_reproduzir`, `player_anterior`, `player_destruir` | dois controladores p e q | navegação em p não afeta q; destruir p mantém q íntegro | conforme | OK |
| T57 | M07 | `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual`, `player_destruir` | controlador `NULL` | 0 / 0 / 0 / `NULL`; destruir não faz nada | conforme | OK |
| T58 | M07 | `player_reproduzir` | música `NULL`, sem atual e com atual | retorna 0; estado preservado (sem atual, ou atual = a) | conforme | OK |
| T59 | M07 | `player_destruir` | destruir o controlador após a navegação | músicas a, b, c, d continuam com os `id` originais (não são liberadas) | conforme | OK |
| T60 | M07 | `player_criar`, `player_destruir` | criar e destruir sem usar | sem erro | conforme | OK |
| T70 | M08 | `fila_criar`, `fila_frente`, `fila_desenfileirar` | fila recém-criada | fila não nula; frente `NULL`; desenfileirar devolve `NULL` | conforme | OK |
| T71 | M08 | `fila_enfileirar`, `fila_frente` | enfileirar a e b | retorna 1 nas duas; frente = a (duas consultas seguidas, sem remover) | conforme | OK |
| T72 | M08 | `fila_desenfileirar`, `fila_enfileirar` | FIFO intercalado: desenfileirar a, enfileirar c, desenfileirar até esvaziar | saem a, b, c na ordem de chegada; depois `NULL` | conforme | OK |
| T73 | M08 | `fila_enfileirar`, `fila_desenfileirar` | reenfileirar a depois de esvaziar | retorna 1; desenfileirar devolve a | conforme | OK |
| T74 | M08 | `fila_enfileirar`, `fila_desenfileirar` | duas filas f e g | operações em f não afetam g | conforme | OK |
| T75 | M08 | `fila_destruir` | sem callback, cargas em variáveis locais | cargas intactas; sem falha | conforme | OK |
| T76 | M08 | `fila_destruir` | cargas no heap; desenfileirar a e liberar manualmente; destruir com callback `liberar` | callback chamado 1 vez (só a carga restante) | conforme | OK |
| T77 | M08 | `fila_enfileirar`, `fila_frente`, `fila_desenfileirar`, `fila_destruir` | `fila == NULL` | 0 / `NULL` / `NULL`; destruir não faz nada | conforme | OK |
| T78 | M08 | `fila_enfileirar`, `fila_desenfileirar` | `tests/test_fila.c`: enfileirar a, b; desenfileirar até esvaziar | saem a, b; depois `NULL` (`test_fila: OK`) | conforme | OK |
| T79 | M08 | `lse_inserir_fim`, `lse_remover` | lista [a, b]: remover a cauda (b) e inserir c no fim | c passa a ser o último; encadeamento íntegro (o `fim` voltou ao nó anterior) | conforme | OK |
| T80 | M08 | `lse_inserir_ordenado`, `lse_inserir_fim`, `lse_remover_inicio` | inserir d e e (empate) no final de forma ordenada e depois b no fim | tamanho 5; esvaziar pelo início devolve a, c, d, e, b | conforme | OK |
| T81 | M08 | `lse_remover_inicio`, `lse_inserir_ordenado`, `lse_remover`, `lse_inserir_fim` | esvaziar a lista, inserir ordenado, remover o único elemento e inserir no fim | tamanho 0 após esvaziar; reutilização correta a cada passagem pela lista vazia | conforme | OK |
| T90 | M09 | `player_proxima`, `player_proximo` | player recém-criado, fila vazia | `player_proxima` devolve `NULL`; `player_proximo` retorna 0 | conforme | OK |
| T91 | M09 | `player_enfileirar`, `player_proxima` | reproduzir A; enfileirar B e C | atual A; próxima B; consultar duas vezes não retira | conforme | OK |
| T92 | M09 | `player_proximo` | com fila B, C e atual A | toca B; próxima passa a ser C; o histórico guarda A | conforme | OK |
| T93 | M09 | `player_proximo`, `player_anterior`, `player_avancar` | A; fila B, C; próximo, anterior, avançar, anterior, próximo | B, A (próxima continua C), B, A, C; depois avançar e próximo retornam 0 | conforme | OK |
| T94 | M09 | `player_enfileirar`, `player_proxima`, `player_proximo` | player `NULL`; música `NULL` | 0 / `NULL` / 0, sem acesso inválido | conforme | OK |
| T95 | M09 | `player_enfileirar`, `player_proximo` | mesma música A duas vezes na fila, sem música atual | cada `player_proximo` consome uma entrada; fila vazia no fim; `player_anterior` retorna 0 | conforme | OK |
| T96 | M09 | `player_reproduzir`, `player_proxima` | tocar B diretamente enquanto B está na frente da fila | a fila não é consumida (próxima continua B) | conforme | OK |
| T97 | M09 | `player_destruir` | dois players p e q com filas; destruir p | fila e atual de q intactas | conforme | OK |
| T98 | M09 | `player_destruir` | destruir após usar a fila | músicas a, b, c continuam com os `id` originais | conforme | OK |
| T100 | M10 | `biblioteca_salvar`, `biblioteca_carregar` | biblioteca vazia | arquivo vazio; carregar devolve lista vazia (não `NULL`) | conforme | OK |
| T101 | M10 | `biblioteca_salvar` | 3 músicas, uma com ID repetido | uma linha por música, na ordem; primeira linha `1;Aquarela;Toquinho;240` | conforme | OK |
| T102 | M10 | `biblioteca_salvar`, `biblioteca_carregar` | salvar, destruir a lista e recarregar | mesma ordem, mesmos campos, duplicatas preservadas | conforme | OK |
| T103 | M10 | `biblioteca_carregar` | arquivo com CRLF, com LF e sem quebra final | aceitos, resultado idêntico | conforme | OK |
| T104 | M10 | `biblioteca_carregar` | 9 arquivos inválidos (duração negativa, id não numérico, título vazio, campo extra, campo ausente, número fora da faixa, linha em branco, erro na 2ª linha, `1x`) | `NULL` em todos, sem vazamento | conforme | OK |
| T105 | M10 | `biblioteca_carregar` | linha de 300 bytes; NUL embutido | `NULL` | conforme | OK |
| T106 | M10 | `biblioteca_salvar` | título com `;`; duração negativa; carga `NULL` | retorna 0; arquivo antigo preservado | conforme | OK |
| T107 | M10 | `biblioteca_salvar`, `biblioteca_carregar` | argumentos `NULL`; caminho vazio; arquivo inexistente; diretório inexistente | 0 / `NULL`, sem falha | conforme | OK |
| T108 | M10 | `biblioteca_carregar` (teste próprio) | título e artista com 79 e 80 bytes; ids `-5`, `+7`, `INT_MIN`, `INT_MAX`; duração `0` e `INT_MAX`; `2147483648`, espaço no número, `+` sozinho, campo vazio | 79 aceito e 80 recusado; extremos aceitos; demais recusados | conforme | OK |
| T109 | M10 | `biblioteca_salvar`, `biblioteca_carregar` (teste próprio) | 6 músicas com ids repetidos, extremos de `int` e acentos UTF-8; regravar a lista carregada | arquivo idêntico após o ciclo | conforme (`M10 (teste próprio): todos os testes passaram.`) | OK |
| T110 | M11 | `test_m11` (kit) | A, B, C: reproduzir A, enfileirar B e C, próximo, anterior, avançar, anterior, próximo; avançar falha; salvar; destruir tudo; carregar; conferir; novo player | fluxo completo sem falha; campos e ordem iguais; player novo vazio | conforme (`M11: integracao aprovada`) | OK |
| T111 | M11 | `sessao_cadastrar` (teste próprio) | título com 79 e 80 caracteres, duração negativa, ID duplicado | 79 aceito; 80, negativa e duplicado recusados | conforme | OK |
| T112 | M11 | `sessao_carregar` (teste próprio) | arquivo inválido e arquivo inexistente com sessão em uso | retorna 0; biblioteca, música atual e fila mantidas | conforme | OK |
| T113 | M11 | `sessao_carregar`, `sessao_musica_na_posicao` (teste próprio) | arquivo com IDs repetidos | duplicatas preservadas; música escolhida pela posição | conforme | OK |
| T114 | M11 | menu (teste próprio) | texto no lugar de número, opção desconhecida, posição inválida, linha longa, CRLF, EOF | mensagem de erro e o programa continua; EOF encerra normalmente | conforme | OK |
| T115 | M11 | menu (teste próprio) | cenário integrado pelo menu; salvar; segunda execução carrega | biblioteca recuperada; player vazio | conforme | OK |
| T116 | M11 | `--roteiro` (teste próprio) | comandos lidos de arquivo | cada linha repetida na saída; menu mostrado uma vez | conforme (`test_app_m11: OK`) | OK |
| T117 | M11 | dois processos (manual) | processo 1 cadastra A, B, C, executa o cenário e salva; processo 2 carrega | 3 músicas na mesma ordem; "Nenhuma música em reprodução" | conforme | OK |
| T118 | M11 | carregar pelo menu (manual) | arquivo `1;A;B;xx` e arquivo inexistente, com 3 músicas na sessão | "Sessão preservada"; listagem continua com A, B, C | conforme | OK |

## Casos-limite
- **Estrutura vazia:** coberta em T03 a T06 (`lse_criar`, `lse_tamanho`, `lse_primeiro`, `lse_destruir`), T12 (`lse_percorrer`), T24 (`lse_remover`), T25 (`lse_remover_inicio`), T30 (`lse_inserir_ordenado`), T40 (pilha vazia), T47 (`pilha_destruir` em pilha vazia), T50 (player sem música) e T70 (fila vazia). Uma lista esvaziada por remoções volta a se comportar como lista nova (T25, T27, T36, T81).
- **Estrutura com um elemento:** coberta em T10 (`lse_inserir_inicio`), T23 e T25 (remoção do único elemento, que deixa a lista vazia e consistente), T27 (reinserção depois de esvaziar), T30 (primeiro elemento da inserção ordenada), T44 (reempilhar após esvaziar), T51 (uma única música: o histórico continua vazio) e T73 (reenfileirar após esvaziar).
- **Chave inexistente:** coberta em T22 (`lse_buscar`) e em T24 e T26 (`lse_remover` devolve `NULL` e não altera a lista).
- **Chave duplicada / empates:** T26 confirma que `lse_buscar` e `lse_remover` atuam só na primeira ocorrência. T34 confirma que `lse_inserir_ordenado` preserva a ordem de chegada entre elementos de mesma chave.
- **Posição da inserção ordenada:** início (T31), fim (T32) e meio (T33), além de lista vazia (T30).
- **Mesma música (M07):** selecionar a referência que já é a atual não altera o estado nem o avanço (T54). A mesma música pode aparecer em posições diferentes do histórico.
- **Argumentos inválidos:** T17, T29, T35, T48, T57, T58 e T77 cobrem lista, pilha, fila ou controlador `NULL`, comparador `NULL` e música `NULL`. `lse_destruir(NULL, ...)`, `pilha_destruir(NULL, ...)`, `fila_destruir(NULL, ...)` e `player_destruir(NULL)` são aceitos e não fazem nada, conforme os contratos.
- **Falha de alocação (estratégia de simulação):** não foi testada de forma automática. As opções avaliadas para simular são:
  - embrulhar o `malloc` com `-Wl,--wrap=malloc`, com uma variável de controle que faz a N-ésima chamada devolver `NULL`;
  - limitar a memória do processo com `ulimit -v`.

  O comportamento esperado, conforme os contratos, é: `lse_criar` devolver `NULL`; `lse_inserir_inicio`, `lse_inserir_fim` e `lse_inserir_ordenado` devolverem 0 sem alterar a lista. **Análise por inspeção do código (M05 a M07):**
  - `lse_inserir_ordenado` aloca o nó antes de qualquer religação, então a lista não muda se a alocação falhar.
  - `pilha_criar` libera o objeto pilha se `lse_criar` falhar.
  - `player_criar` libera o que já alocou se uma das pilhas falhar.
  - `player_reproduzir` empilha a atual no histórico antes de trocar a atual e de esvaziar o avanço; se o empilhamento falhar, retorna 0 com o estado intacto.
  - `player_anterior` e `player_avancar` consultam o topo, empilham no destino e só então desempilham da origem, preservando o estado em caso de falha.
  - `fila_criar` libera o objeto fila se `lse_criar` falhar.
  - `lse_inserir_fim` aloca o nó antes de tocar no `fim`, então a lista fica intacta se a alocação falhar.
- **Estados do ponteiro `fim` (M08):** o `fim` é privado e só é observável pelo comportamento de `lse_inserir_fim`. T79 a T81 cobrem remover a cauda e inserir no fim, inserir ordenado no final (com empate) e esvaziar e reutilizar a lista.
- **Limitação conhecida (carga `NULL`):** `lse_primeiro` devolve `NULL` tanto para lista vazia quanto para um primeiro nó com carga `NULL` (ver "Carga `NULL`" nos contratos). Por isso os testes de `lse_buscar` e `lse_remover` não usam carga `NULL`, e só `lse_tamanho` diferencia os dois casos. Pela mesma razão, a pilha e a fila não aceitam `NULL` como carga útil (ambíguo com estrutura vazia), e o player não armazena `NULL` nas pilhas.
- **Referências pendentes (M07 a M11):** o player guarda referências emprestadas (atual, histórico, avanço e fila). Como o player não tem operação para retirar referências, a aplicação final **não oferece exclusão de músicas**, e a biblioteca só é liberada depois do player. Não há teste de exclusão porque a operação não existe.
- **Fila (M09):** fila vazia (T90), mesma música duas vezes (T95), tocar direto sem consumir a fila (T96), player e música `NULL` (T94) e filas independentes (T97).
- **Persistência (M10):** biblioteca vazia (T100), duplicatas (T101), CRLF/LF/sem quebra final (T103), nove tipos de arquivo inválido (T104), linha longa e NUL (T105), limites de 79 e 80 bytes e extremos de `int` (T108), arquivo antigo preservado quando o salvamento falha (T106).
- **Aplicação (M11):** cadastro nos limites e ID duplicado (T111), arquivo inválido ou inexistente (T112, T118), IDs duplicados vindos de arquivo (T113), entradas inválidas, linha longa e EOF (T114).

## Otimização do ponteiro `fim` (M08)
O teste `test_m08` foi executado **antes** (só com a fila, `lse_inserir_fim` ainda percorrendo a lista) e **depois** da otimização.

| Item | Antes | Depois |
|---|---|---|
| `test_m08` | aprovados | aprovados |
| `test_fila` | OK | OK |
| Laços `while` em `lse_inserir_fim` (inspeção do código) | 1 | 0 |
| Custo de `lse_inserir_fim` / `fila_enfileirar` | O(n) | O(1) |
| Regressão (M02 a M08, `test_lse`, `test_pilha`, `test_musica`) | n/a | todos passam |

**Verificação dos testes (mutação):** reintroduzimos de propósito o esquecimento de atualizar o `fim` e conferimos que `test_m08` falha em cada caso: `lse_inserir_inicio` em lista vazia, `lse_remover` do último nó, `lse_inserir_ordenado` no final e `lse_inserir_fim`.

**Caso não detectável por teste:** esquecer de zerar o `fim` em `lse_remover_inicio` ao esvaziar a lista não altera nenhum comportamento observável, porque todos os caminhos de inserção reescrevem o `fim` em lista vazia antes de usá-lo. Mesmo assim viola o invariante (vazia ⇒ `fim == NULL`) e deixa um ponteiro pendente. Foi justificado por inspeção: `lse_remover_inicio` faz `if (lista->inicio == NULL) lista->fim = NULL;`.

## Memória
**Ferramentas:** `gcc` com `-std=c11 -Wall -Wextra -Wpedantic -g`, `make` (Makefile principal e `Makefile.incremental` de cada missão) e AddressSanitizer/UBSan (`-fsanitize=address,undefined`) para diagnosticar acessos inválidos e vazamentos.

**Comandos de compilação e execução:**

```sh
make build/test_musica && ./build/test_musica                       # M01
make -f missoes/M02/Makefile.incremental test_m02                   # M02
make -f missoes/M03/Makefile.incremental test_m03                   # M03
make -f missoes/M04/Makefile.incremental test_m04                   # M04
make -f missoes/M05/Makefile.incremental test_m05                   # M05
make -f missoes/M06/Makefile.incremental test_m06                   # M06
make -f missoes/M07/Makefile.incremental test_m07                   # M07
make -f missoes/M08/Makefile.incremental test_m08                   # M08
make -f missoes/M09/Makefile.incremental test_m09                   # M09
make test_m10                                                       # M10
make test_m11                                                       # M11 (integração)
make test                                                           # musica, lse, pilha, fila e test_app
make test_missoes                                                   # regressão M03 a M11
```

**Sanitizadores da M11:**

```sh
make test_m11_san      # integração (kit) com ASan + UBSan
make test_app_san      # teste próprio da aplicação com ASan + UBSan
```

**Verificação de memória (exemplo, M04):**

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined \
    missoes/M04/test_m04.c src/lse.c -o build/m04 && ./build/m04
```

## Problemas encontrados e corrigidos

### M01
**Erro 02 — `musica_criar` sem proteção de tamanho nem de `NULL`.**
A versão do kit copiava `titulo` e `artista` com `strcpy`, sem limite: textos com mais de 79 caracteres estouravam os vetores `titulo[80]` e `artista[80]` (`heap-buffer-overflow` no AddressSanitizer). Também não tratava `titulo`/`artista` `NULL` (falha de segmentação) nem falha de `malloc`, e tinha linhas sem efeito (`(int)id;`) que geravam 4 warnings com `-Wextra`. O `test_musica` do kit só cobre o caso feliz e não detectava o problema. Detectado ao revisar o código na M08.

**Correção:** função auxiliar `copiar_texto` com `strncpy` e terminador `'\0'` explícito (truncamento em 79 caracteres); `musica_criar` devolve `NULL` se `titulo` ou `artista` forem `NULL` ou se o `malloc` falhar; removidas as linhas sem efeito. Verificado com um teste de limites temporário (textos de 199 caracteres e argumentos `NULL`, ainda não versionado em `tests/`) e com o `test_musica` do kit.

### M02
Nenhum problema registrado.

### M03

**Erro 01 — Acesso de memória inválido em `lse_destruir`.**
A linha `destruir(atual->carga)` chamava a função `destruir`, recebida como parâmetro. O código não previa o caso `destruir == NULL`, e a chamada a um ponteiro de função nulo causava erro (falha de segmentação) quando os testes da M03 chamavam `lse_destruir(l, NULL)`.

**Correção:** adicionada a condição `if (destruir != NULL) {` antes da chamada ao callback, conforme o contrato (o parâmetro `destruir_carga` é opcional).

### M04
Nenhum problema registrado.

### M05
Nenhum problema registrado no código.

### M06
Nenhum problema registrado.

### M07
Nenhum problema registrado.

### M08
Nenhum problema registrado no código.

### M09
**Erro 03 — funções declaradas mas não implementadas.**
`make test_missoes` não ligava o `test_m09` (`undefined reference to player_proxima, player_proximo, player_enfileirar`): o `player.h` declarava as funções, mas `player.c` não as implementava.

**Correção:** a fila foi integrada ao player. `player_proximo` consulta a frente, reproduz e só então retira, para uma falha não perder a entrada.

**Erro 04 — `test_m07` deixou de ligar.**
Com o player usando a fila, o `Makefile.incremental` da M07 não listava `src/fila.c` (`undefined reference to fila_*`).

**Correção:** `src/fila.c` foi acrescentado ao alvo da M07.

### M10
**Erro 05 — rascunho de persistência não compilava.**
`persistencia.h` e `persistencia.c` do repositório não tinham proteção de inclusão, usavam `#include <lse.h>` em vez de aspas, declaravam `biblioteca_salvar` com assinatura diferente do header, usavam `malloc` sem `<stdlib.h>` e atribuíam a um tipo opaco.

**Correção:** os dois arquivos foram reescritos a partir do contrato do enunciado. Depois disso `make test_m10` e `make test_missoes` passaram.

### M11
Nenhum defeito de código nos testes finais. Três decisões de projeto resolveram dificuldades da integração:
1. O callback de `lse_percorrer` recebe só a carga, mas a aplicação precisava listar e consultar por posição. **Solução:** contextos `static` temporários, sem mudar a interface da LSE (não reentrante).
2. IDs repetidos vindos de arquivo não permitem escolher uma música só pelo ID. **Solução:** selecionar e enfileirar pela posição na biblioteca.
3. Com a entrada redirecionada de um arquivo, os comandos não aparecem na saída. **Solução:** modo `--roteiro`, que repete cada linha lida.

## Evidências M11
Ambiente: Linux, `gcc 13.3.0`, `-std=c11 -Wall -Wextra -Wpedantic -g`, sem warnings.

| Caso/comando | Esperado | Obtido | Status |
|---|---|---|---|
| `make` | compila sem warnings | conforme | OK |
| `make test` | aprovação | `test_musica`, `test_lse`, `test_pilha`, `test_fila` e `test_app_m11` OK | OK |
| `make test_missoes` | aprovação | M03 a M11 aprovados | OK |
| `make test_m11` | aprovação | `M11: integracao aprovada` | OK |
| `make test_m11_san` | sem diagnósticos | sem erros nem vazamentos | OK |
| `make test_app_san` | sem diagnósticos | sem erros nem vazamentos | OK |
| testes M03 a M10 e `test_persistencia` com ASan e UBSan | sem diagnósticos | sem erros nem vazamentos | OK |
| duas execuções (dois processos) | biblioteca recuperada | A, B, C na mesma ordem; player vazio (T117) | OK |
| arquivo inválido ou inexistente | sessão preservada | mensagem "Sessão preservada"; biblioteca intacta (T118) | OK |
| teste próprio | limites, duplicatas, carga inválida, menu | T111 a T116 | OK |eito.