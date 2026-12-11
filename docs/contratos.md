# Contratos dos TADs
Para **cada função**, preencher:
- Nome e assinatura:
- Pré-condições:
- Pós-condições:
- Valor de retorno em sucesso/falha:
- Quem aloca/libera a memória:
- Invariantes preservadas:
- Testes associados:

## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.
- (M08) `fim == NULL` se e somente se `inicio == NULL`.
- (M08) Se a lista não está vazia, `fim` aponta para o último nó (`fim->prox == NULL`); com um único nó, `inicio == fim`.

### `musica_criar` — M01
- **Assinatura:** `t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao);`
- **Pré-condições:** `titulo` e `artista` são strings C terminadas em `'\0'` (ou `NULL`, caso tratado como falha). `id` e `duracao` não são validados. A unidade de `duracao` não está fixada em `musica.h`; adotar segundos (os testes usam `180`).
- **Pós-condições:** em sucesso, existe um `t_musica` no heap com `id` e `duracao` copiados e `titulo`/`artista` copiados por valor. Textos com mais de 79 caracteres são **truncados**, e o vetor termina sempre em `'\0'`.
- **Retorno:** ponteiro para a nova música; `NULL` se `titulo == NULL`, `artista == NULL` ou `malloc` falhar.
- **Memória:** aloca um único bloco (`sizeof(t_musica)`); as strings não têm alocação própria. O chamador recebe a posse e deve liberar com `musica_destruir` (na prática, a biblioteca).
- **Invariantes:** `titulo[79] == '\0'` e `artista[79] == '\0'` após qualquer chamada bem-sucedida.
- **Testes:** `tests/test_musica.c`. O teste de limites (textos de 199 caracteres, `titulo == NULL`) citado no diário da M01 ainda não está versionado em `tests/`.

### `musica_destruir` — M01
- **Assinatura:** `void musica_destruir(void *carga);`
- **Pré-condições:** `carga != NULL` e aponta para um `t_musica` criado por `musica_criar` e ainda não destruído. Nenhuma fila ou histórico pode guardar referência a essa música.
- **Pós-condições:** a memória é liberada; qualquer ponteiro para a música passa a ser inválido.
- **Retorno:** `void`. `carga == NULL` é violação de pré-condição (`assert`).
- **Memória:** é o único ponto que libera um `t_musica`. A assinatura `void *` é intencional, para servir de callback de `lse_destruir`.
- **Invariantes:** nenhuma (o tipo não tem estado compartilhado).
- **Testes:** `tests/test_musica.c` (chamada normal).

---

## TAD `t_lse`

### `lse_criar` — M02
- **Assinatura:** `t_lse *lse_criar(void);`
- **Pré-condições:** nenhuma.
- **Pós-condições:** lista vazia (`inicio == NULL`, `tamanho == 0`).
- **Retorno:** ponteiro para a lista; `NULL` se `malloc` falhar.
- **Memória:** aloca apenas o `t_lse`. O chamador libera com `lse_destruir`.
- **Invariantes:** estabelece as invariantes da lista vazia. (M08: `fim == NULL`.)
- **Testes:** `tests/test_lse.c`; M02 `teste_lista_vazia`; M03 `teste_lista_vazia`.

### `lse_tamanho` — M02
- **Assinatura:** `int lse_tamanho(const t_lse *lista);`
- **Pré-condições:** `lista != NULL`.
- **Pós-condições:** lista inalterada.
- **Retorno:** número de nós (`>= 0`); `0` em lista recém-criada. Custo O(1).
- **Memória:** nenhuma alocação ou liberação.
- **Invariantes:** apenas lê `tamanho`; depende da invariante "nós alcançáveis == `tamanho`".
- **Testes:** `tests/test_lse.c`; M02; M03 (após cada inserção); M04 (`conferir`).

### `lse_primeiro` — M02
- **Assinatura:** `void *lse_primeiro(const t_lse *lista);`
- **Pré-condições:** `lista != NULL`.
- **Pós-condições:** lista inalterada; o nó **não** é removido.
- **Retorno:** carga do primeiro nó; `NULL` se a lista estiver vazia (ou se a carga do primeiro nó for `NULL`; ver "Carga `NULL`").
- **Memória:** nenhuma; a posse da carga não muda.
- **Invariantes:** apenas lê `inicio`.
- **Testes:** `tests/test_lse.c`; M02; M03 (`teste_encadeamento_e_percurso`, `teste_carga_generica`). Não há teste de lista válida com carga `NULL`.

### `lse_inserir_inicio` — M03
- **Assinatura:** `int lse_inserir_inicio(t_lse *lista, void *carga);`
- **Pré-condições:** `lista != NULL` para haver sucesso (`NULL` é tolerado e vira falha). `carga` pode ser qualquer ponteiro, inclusive `NULL`, e deve permanecer válida enquanto estiver na lista.
- **Pós-condições:** em sucesso, o novo nó é o primeiro e aponta para o antigo primeiro; `tamanho` aumenta em 1; a ordem relativa dos demais nós não muda. Em falha, a lista fica intacta.
- **Retorno:** `1` sucesso; `0` se `lista == NULL` ou se faltar memória para o nó. Custo O(1).
- **Memória:** aloca um nó; guarda o **ponteiro** da carga, sem copiá-la. O chamador continua dono da carga.
- **Invariantes:** preserva todas (lista vazia → `inicio` passa a ser o novo nó, que tem `prox == NULL`). M08: se a lista estava vazia, o novo nó também passa a ser o `fim`.
- **Testes:** `tests/test_lse.c`; M03 (`teste_encadeamento_e_percurso`, `teste_carga_generica` e `lse_inserir_inicio(NULL, NULL) == 0`); M04 (`teste_remocao_e_reinsercao`, `teste_argumentos_invalidos`).

### `lse_inserir_fim` — M04
- **Assinatura:** `int lse_inserir_fim(t_lse *lista, void *carga);`
- **Pré-condições:** as mesmas de `lse_inserir_inicio`.
- **Pós-condições:** em sucesso, o novo nó é o último (`prox == NULL`) e o antecessor aponta para ele; `tamanho` aumenta em 1; em lista vazia, `inicio` aponta para o novo nó. Em falha, a lista fica intacta.
- **Retorno:** `1` sucesso; `0` se `lista == NULL` ou sem memória. Custo O(1) a partir da M08, com o ponteiro `fim` (na M04 era O(n), pois percorria a cadeia). O comportamento observável é o mesmo.
- **Memória:** aloca um nó; não copia a carga.
- **Invariantes:** preserva todas. M08: o novo nó passa a ser o `fim`.
- **Testes:** M04 (`teste_inserir_fim_e_buscar`, `teste_remover_cabeca_meio_cauda`, `teste_remocao_e_reinsercao`, `teste_generico_musicas`, `teste_argumentos_invalidos`).

### `lse_remover_inicio` — M04
- **Assinatura:** `void *lse_remover_inicio(t_lse *lista);`
- **Pré-condições:** nenhuma (lista `NULL` ou vazia é tolerada).
- **Pós-condições:** se havia nós, o primeiro é desligado, `inicio` avança para o seguinte e `tamanho` diminui em 1. Em lista vazia ou `NULL`, nada muda.
- **Retorno:** carga do nó removido; `NULL` se `lista == NULL` ou lista vazia. Custo O(1).
- **Memória:** libera **somente o nó**. A carga é devolvida e a posse passa ao chamador.
- **Invariantes:** preserva todas; ao remover o único nó, `inicio == NULL` e `tamanho == 0`. M08: ao esvaziar a lista, `fim` volta a `NULL`.
- **Testes:** `tests/test_lse.c`; M04 (`teste_remover_inicio`, `teste_argumentos_invalidos`).

### `lse_buscar` — M04
- **Assinatura:** `void *lse_buscar(const t_lse *lista, const void *chave, t_comparador comparar);`
- **Pré-condições:** `comparar != NULL`; `comparar(carga, chave)` devolve `0` se casam e não modifica nenhum dos argumentos. `chave` é opaca para a lista. O comparador recebe a carga de cada nó, inclusive `NULL` se houver.
- **Pós-condições:** lista inalterada.
- **Retorno:** a **primeira** carga (do início para o fim) com `comparar(carga, chave) == 0`; `NULL` se não houver, se `lista == NULL` ou se `comparar == NULL`. Custo O(n).
- **Memória:** nenhuma; a carga continua na lista e com o mesmo dono.
- **Invariantes:** não altera nenhuma.
- **Testes:** M04 (`teste_inserir_fim_e_buscar`, `teste_remover_chave_duplicada`, `teste_generico_musicas`, `teste_argumentos_invalidos`).

### `lse_remover` — M04
- **Assinatura:** `void *lse_remover(t_lse *lista, const void *chave, t_comparador comparar);`
- **Pré-condições:** as mesmas de `lse_buscar`.
- **Pós-condições:** remove **apenas o primeiro** nó correspondente. Se era o primeiro, `inicio` avança; caso contrário, o antecessor passa a apontar para o sucessor. `tamanho` diminui em 1. Se não houver correspondência, nada muda.
- **Retorno:** carga removida; `NULL` se não encontrou, se `lista == NULL` ou se `comparar == NULL`. Custo O(n).
- **Memória:** libera **somente o nó**; a carga volta ao chamador, que decide se a destrói.
- **Invariantes:** preserva todas; remover o último nó da cadeia deixa o novo último com `prox == NULL`. M08: se o nó removido era o `fim`, o `fim` passa a ser o anterior (`NULL` se era o único).
- **Testes:** M04 (`teste_remover_cabeca_meio_cauda`, `teste_remover_chave_duplicada`, `teste_remocao_e_reinsercao`, `teste_generico_musicas`, `teste_argumentos_invalidos`).

### `lse_percorrer` — M03
- **Assinatura:** `void lse_percorrer(const t_lse *lista, t_lse_visitar cb_visitar);`
- **Pré-condições:** nenhuma (`lista == NULL` ou `cb_visitar == NULL` é tolerado). Durante o percurso, o callback **não pode inserir, remover nem destruir nós** da mesma lista, pois o percurso lê `prox` depois do callback (comportamento indefinido).
- **Pós-condições:** lista inalterada pela própria função.
- **Retorno:** `void`. Chama `cb_visitar(carga)` uma vez por nó, do início ao fim, inclusive para cargas `NULL`. Em lista vazia, não chama o callback. Custo O(n).
- **Memória:** nenhuma.
- **Invariantes:** não altera nenhuma.
- **Testes:** M03 (`teste_lista_vazia`, `teste_encadeamento_e_percurso`, `teste_carga_generica`); M04 (`conferir`).

### `lse_destruir` — M02/M03
- **Assinatura:** `void lse_destruir(t_lse *lista, void (*destruir_carga)(void *));`
- **Pré-condições:** `lista` pode ser `NULL` (nada acontece) e não pode ser usada depois da chamada. `destruir_carga` pode ser `NULL`. Se não for, deve aceitar qualquer carga que esteja na lista.
- **Pós-condições:** todos os nós e o `t_lse` são liberados. Com `destruir_carga != NULL`, ele é chamado **uma vez por nó**, do início ao fim, antes de liberar aquele nó.
- **Retorno:** `void`.
- **Memória:** libera nós e lista sempre; libera cargas **só via callback**. Não presume que a carga esteja no heap. Com `destruir_carga == NULL`, as cargas ficam intactas e continuam sob responsabilidade de quem as criou.
- **Invariantes:** a lista deixa de existir; não há invariante a preservar.
- **Testes:** `tests/test_lse.c`; M02; M03 (`teste_destruicao_com_callback`, destruição com `NULL`); M04 (todas terminam com `lse_destruir(l, NULL)`).

### `lse_inserir_ordenado` — M05
- **Assinatura:** `int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar);`
- **Pré-condições:** `lista != NULL` e `comparar != NULL` para haver sucesso (argumento `NULL` é tolerado e vira falha, sem `assert`). A lista já está ordenada de forma crescente pelo **mesmo critério** `comparar`; a função não corrige lista desordenada, e usar critérios diferentes em inserções na mesma lista deixa a posição do novo nó sem garantia. O comparador não modifica as cargas.
- **Comparação:** chamada como `comparar(carga_existente, carga_nova)`; os dois argumentos são **cargas** (na busca por chave da M04, o segundo argumento é uma chave). O resultado é negativo, zero ou positivo conforme a primeira carga seja menor, igual ou maior que a segunda.
- **Pós-condições:** em sucesso, o novo nó é inserido antes do primeiro nó cuja carga seja **maior** que a nova, ou no fim, se não houver. Em empate, entra **depois** dos iguais já existentes (inserção estável: preserva a ordem de chegada). `tamanho` aumenta exatamente em 1 e a ordem relativa dos demais nós não muda. Em falha, a lista fica intacta (o nó é alocado antes de qualquer religação).
- **Retorno:** `1` sucesso; `0` se `lista == NULL`, `comparar == NULL` ou se faltar memória para o nó. Custo: tempo O(n) no pior caso (inserção no fim) e O(1) quando a posição é o início; espaço O(1) além do nó.
- **Memória:** aloca um nó; guarda o **ponteiro** da carga, sem copiá-la (nenhuma cópia de `t_musica`). O chamador continua dono da carga.
- **Invariantes:** preserva todas as invariantes da LSE (`inicio` aponta para o primeiro nó ou `NULL`; o último nó aponta para `NULL`; sem ciclos) e mantém a lista ordenada segundo `comparar`. M08: se o nó entra no final (inclusive em empates), ele passa a ser o `fim`.
- **Testes:** `missoes/M05/test_m05.c` (`teste_vazia_inicio_meio_fim`, `teste_duplicados_estaveis`, `teste_invalido_e_reinsercao`). A falha de alocação não é simulada.

---

## TAD `t_pilha` — M06

A pilha é implementada por **composição** com a LSE: `struct pilha { t_lse *lista; };` é privada em `pilha.c` e o **topo é o início da lista**. Toda operação delega a funções públicas `lse_*`, sem acessar `t_elem` nem campos de `t_lse` e sem duplicar encadeamento. A pilha **não copia cargas** e deve receber cargas **não nulas** nesta missão, porque `NULL` é ambíguo com o retorno de pilha vazia.

## Invariantes da pilha
- Uma pilha válida tem `lista != NULL`, e a lista respeita as invariantes da LSE.
- Ordem LIFO: `pilha_desempilhar` devolve as cargas na ordem inversa à empilhagem.
- Instâncias são independentes (cada pilha tem a sua lista).

### `pilha_criar` — M06
- **Assinatura:** `t_pilha *pilha_criar(void);`
- **Pré-condições:** nenhuma.
- **Pós-condições:** pilha vazia, com uma lista vazia associada.
- **Retorno:** ponteiro para a pilha; `NULL` se o `malloc` da pilha ou o `lse_criar` falhar. Em falha parcial (lista não criada), o objeto pilha já alocado é liberado, sem deixar alocação parcial.
- **Memória:** aloca o `t_pilha` e, por `lse_criar`, o `t_lse`. O chamador libera com `pilha_destruir`.
- **Invariantes:** estabelece as invariantes da pilha vazia.
- **Testes:** `tests/test_pilha.c`; M06 (`lifo`, `independentes`, `propriedade`).

### `pilha_empilhar` — M06
- **Assinatura:** `int pilha_empilhar(t_pilha *pilha, void *carga);`
- **Pré-condições:** `pilha != NULL` (`NULL` é tolerado e vira falha). `carga` não nula (ver acima) e válida enquanto estiver na pilha.
- **Pós-condições:** em sucesso, a carga é o novo topo e o tamanho aumenta em 1. Em falha, a pilha fica inalterada.
- **Retorno:** `1` sucesso; `0` se `pilha == NULL` ou se faltar memória. Delega a `lse_inserir_inicio`. Custo O(1).
- **Memória:** aloca um nó; não copia a carga, e o chamador continua dono dela.
- **Invariantes:** preserva todas.
- **Testes:** `tests/test_pilha.c`; M06 (`lifo`, `independentes`, `propriedade`, `invalidos`).

### `pilha_desempilhar` — M06
- **Assinatura:** `void *pilha_desempilhar(t_pilha *pilha);`
- **Pré-condições:** nenhuma (`NULL` e pilha vazia são tolerados).
- **Pós-condições:** se havia elementos, o topo é removido e o tamanho diminui em 1. Em pilha vazia ou `NULL`, nada muda.
- **Retorno:** carga do topo; `NULL` se a pilha estiver vazia ou for `NULL`. Delega a `lse_remover_inicio`. Custo O(1).
- **Memória:** libera **somente o nó**. A carga é devolvida **sem ser liberada**, e a posse passa ao chamador.
- **Invariantes:** preserva todas; ao remover o último elemento, a pilha volta ao estado de vazia.
- **Testes:** `tests/test_pilha.c`; M06 (`lifo`, `independentes`, `propriedade`, `invalidos`).

### `pilha_topo` — M06
- **Assinatura:** `void *pilha_topo(const t_pilha *pilha);`
- **Pré-condições:** nenhuma (`NULL` e pilha vazia são tolerados).
- **Pós-condições:** pilha inalterada; o topo **não** é removido.
- **Retorno:** carga do topo; `NULL` se a pilha estiver vazia ou for `NULL`. Delega a `lse_primeiro`. Custo O(1).
- **Memória:** nenhuma; a posse da carga não muda.
- **Invariantes:** apenas lê.
- **Testes:** M06 (`lifo`: duas consultas seguidas devolvem o mesmo topo; `independentes`; `invalidos`).

### `pilha_destruir` — M06
- **Assinatura:** `void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *));`
- **Pré-condições:** `pilha` pode ser `NULL` (nada acontece) e não pode ser usada depois da chamada. `destruir_carga` pode ser `NULL`.
- **Pós-condições:** todos os nós, a lista e o objeto pilha são liberados. Com `destruir_carga != NULL`, ele é chamado **uma vez por carga ainda na pilha**; cargas já desempilhadas não são afetadas. Com `destruir_carga == NULL`, as cargas ficam intactas (referências emprestadas, como as músicas da biblioteca).
- **Retorno:** `void`. Repassa o callback a `lse_destruir`. Custo O(n), desconsiderando o custo do callback.
- **Memória:** libera nós, lista e pilha sempre; libera cargas só via callback.
- **Invariantes:** a pilha deixa de existir.
- **Testes:** `tests/test_pilha.c`; M06 (`propriedade`, com e sem callback e pilha vazia; `invalidos`, com `NULL`).

---

## TAD `t_player` — M07

O controlador de navegação é implementado por **composição de duas pilhas** independentes e, a partir da M09, de uma **fila de reprodução**. A representação é privada em `player.c`:
`struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; t_fila *fila; };`
Usa apenas as interfaces públicas de `pilha.h` e `fila.h`. As músicas são **referências emprestadas**: o player nunca as aloca nem as libera, e a biblioteca (ou o chamador, nos testes) é a proprietária.

## Invariantes do player
- `atual == NULL` somente antes da primeira reprodução; nesse estado as duas pilhas estão vazias.
- As pilhas `historico` e `avanco` **nunca armazenam `NULL`**.
- O topo de `historico` é a música tocada imediatamente antes da atual; o topo de `avanco` é a próxima, depois de voltar.
- A mesma música pode aparecer em posições diferentes do histórico (por exemplo, A, B, A), mas selecionar a mesma referência que já é a atual não altera nada.
- Uma nova reprodução esvazia o `avanco` (ramificação do histórico).
- (M09) A `fila` nunca armazena `NULL`. Ela é independente da navegação: enfileirar não altera `atual`, `historico` nem `avanco`, e tocar uma música diretamente não consome a fila.
- (M09) A mesma referência pode aparecer mais de uma vez na fila.

### `player_criar` — M07
- **Assinatura:** `t_player *player_criar(void);`
- **Pré-condições:** nenhuma.
- **Pós-condições:** sem música atual e com histórico e avanço vazios.
- **Retorno:** ponteiro para o controlador; `NULL` em falha. Em falha parcial libera o que já alocou (se `avanco` falhar, destrói `historico` e libera o controlador; se a `fila` falhar, destrói também `avanco`).
- **Memória:** aloca o `t_player`, duas pilhas e a fila. O chamador libera com `player_destruir`.
- **Invariantes:** estabelece o estado inicial.
- **Testes:** M07 (`navegacao`, `independentes`, `invalidos`).

### `player_reproduzir` — M07
- **Assinatura:** `int player_reproduzir(t_player *p, t_musica *m);`
- **Pré-condições:** `p != NULL` e `m != NULL` (violação é rejeitada com retorno 0, sem `assert`). `m` deve permanecer válida enquanto referenciada pelo player.
- **Pós-condições:**
  - Se `m` é a mesma referência da atual: sucesso **sem alteração** (o avanço é preservado).
  - Caso contrário: se havia música atual, ela é empilhada no `historico`; `m` passa a ser a atual; o `avanco` é esvaziado, sem liberar as músicas. A primeira reprodução não empilha `NULL`.
  - Se o empilhamento falhar, retorna 0 com o estado anterior intacto (o `avanco` só é esvaziado depois do sucesso).
- **Retorno:** `1` sucesso; `0` se `p` ou `m` forem `NULL` ou se faltar memória. Custo O(1) quando o avanço está vazio e O(k) para esvaziá-lo, com k o tamanho do avanço.
- **Memória:** aloca um nó no histórico quando há música atual; não copia nem libera músicas.
- **Invariantes:** preserva todas.
- **Testes:** M07 (`navegacao`, `independentes`, `invalidos`).

### `player_anterior` — M07
- **Assinatura:** `int player_anterior(t_player *p);`
- **Pré-condições:** nenhuma (`NULL` é tolerado e vira falha).
- **Pós-condições:** se o histórico estiver vazio, nada muda. Caso contrário, a atual é empilhada no `avanco` e o topo do `historico` passa a ser a atual e sai do histórico. A ordem é: consultar o topo, empilhar no destino e só então desempilhar da origem, de modo que uma falha de alocação deixe o estado anterior intacto.
- **Retorno:** `1` se voltou; `0` se `p == NULL`, se o histórico estiver vazio ou se faltar memória. Custo O(1).
- **Memória:** aloca um nó no `avanco`; libera o nó do `historico`. Músicas intactas.
- **Invariantes:** preserva todas.
- **Testes:** M07 (`navegacao`, `independentes`, `invalidos`).

### `player_avancar` — M07
- **Assinatura:** `int player_avancar(t_player *p);`
- **Pré-condições:** nenhuma (`NULL` é tolerado e vira falha).
- **Pós-condições:** operação simétrica a `player_anterior`, com o `avanco` como origem e o `historico` como destino.
- **Retorno:** `1` se avançou; `0` se `p == NULL`, se o avanço estiver vazio ou se faltar memória. Custo O(1).
- **Memória:** aloca um nó no `historico`; libera o nó do `avanco`. Músicas intactas.
- **Invariantes:** preserva todas.
- **Testes:** M07 (`navegacao`, `invalidos`).

### `player_atual` — M07
- **Assinatura:** `t_musica *player_atual(const t_player *p);`
- **Pré-condições:** nenhuma.
- **Pós-condições:** controlador inalterado.
- **Retorno:** a referência da música atual; `NULL` se não houver música ou se `p == NULL`. Custo O(1).
- **Memória:** nenhuma; a posse da música não muda.
- **Invariantes:** apenas lê.
- **Testes:** M07 (`navegacao`, `independentes`, `invalidos`).

### `player_destruir` — M07
- **Assinatura:** `void player_destruir(t_player *p);`
- **Pré-condições:** `p` pode ser `NULL` (nada acontece) e não pode ser usado depois da chamada.
- **Pós-condições:** as duas pilhas, a fila e o controlador são liberados. As músicas (a atual, as das pilhas e as da fila) **nunca** são liberadas, e estruturas de outros controladores não são afetadas.
- **Retorno:** `void`. Usa `pilha_destruir(..., NULL)` e `fila_destruir(..., NULL)`. Custo O(n), com n o total de referências nas pilhas e na fila.
- **Memória:** libera pilhas, fila e controlador; não libera músicas.
- **Invariantes:** o controlador deixa de existir.
- **Testes:** M07 (`navegacao`, com verificação de que as músicas continuam intactas; `independentes`; `invalidos`); M09 (`integracao`, `limites`).

### `player_enfileirar` — M09
- **Assinatura:** `int player_enfileirar(t_player *p, t_musica *m);`
- **Pré-condições:** `p != NULL` e `m != NULL` (violação vira retorno 0). `m` deve ser uma referência válida da biblioteca e permanecer válida enquanto estiver na fila.
- **Pós-condições:** em sucesso, `m` é a última da fila. Música atual, histórico e avanço não mudam. Em falha, nada muda.
- **Retorno:** `1` sucesso; `0` se `p` ou `m` forem `NULL` ou se faltar memória. Custo O(1).
- **Memória:** aloca um nó na fila; não copia nem libera a música.
- **Invariantes:** preserva todas. A mesma música pode ser enfileirada várias vezes.
- **Testes:** M09 (`integracao`, `limites`); M11 (`test_m11`).

### `player_proxima` — M09
- **Assinatura:** `t_musica *player_proxima(const t_player *p);`
- **Pré-condições:** nenhuma.
- **Pós-condições:** apenas consulta; o player fica inalterado.
- **Retorno:** a música na frente da fila; `NULL` se a fila estiver vazia ou `p == NULL`. Custo O(1).
- **Memória:** nenhuma; a posse não muda.
- **Invariantes:** apenas lê.
- **Testes:** M09 (`integracao`, `limites`); M11 (`test_m11`).

### `player_proximo` — M09
- **Assinatura:** `int player_proximo(t_player *p);`
- **Pré-condições:** nenhuma (`NULL` vira falha).
- **Pós-condições:** consulta a frente da fila, reproduz essa música com `player_reproduzir` (a atual vai para o histórico e o avanço é esvaziado) e **só então** retira a entrada da fila. Se a reprodução falhar, a fila e o restante do estado ficam intactos. Se a frente já é a música atual, a reprodução não altera nada, mas a entrada é consumida.
- **Retorno:** `1` se tocou a próxima; `0` se `p == NULL`, a fila estiver vazia ou faltar memória. Custo O(1) quando o avanço está vazio.
- **Memória:** aloca um nó no histórico (quando há música atual) e libera o nó da fila; músicas intactas.
- **Invariantes:** preserva todas.
- **Testes:** M09 (`integracao`, `limites`); M11 (`test_m11`).

**Referências pendentes:** se uma música fosse excluída da biblioteca enquanto ainda estivesse em `atual`, `historico`, `avanco` ou `fila`, a referência ficaria pendente. O player não tem operação para retirar referências, por isso a aplicação final (M11) **não oferece exclusão** e a biblioteca só é liberada depois do player.

---

## TAD `t_fila` — M08

A fila é implementada por **composição** com a LSE: `struct fila { t_lse *lista; };` é privada em `fila.c`, a **frente é o início da lista** e a inserção é feita no **fim**. Toda operação delega a funções públicas `lse_*`, sem acessar `t_elem` nem campos de `t_lse` e sem duplicar encadeamento. A fila **não copia cargas** e deve receber cargas **não nulas**, porque `NULL` é ambíguo com o retorno de fila vazia.

## Invariantes da fila
- Uma fila válida tem `lista != NULL`, e a lista respeita as invariantes da LSE (incluindo as do `fim`).
- Ordem FIFO: `fila_desenfileirar` devolve as cargas na ordem de chegada.
- Instâncias são independentes (cada fila tem a sua lista).

### `fila_criar` — M08
- **Assinatura:** `t_fila *fila_criar(void);`
- **Pré-condições:** nenhuma.
- **Pós-condições:** fila vazia, com uma lista vazia associada.
- **Retorno:** ponteiro para a fila; `NULL` se o `malloc` da fila ou o `lse_criar` falhar. Em falha parcial (lista não criada), o objeto fila já alocado é liberado.
- **Memória:** aloca o `t_fila` e, por `lse_criar`, o `t_lse`. O chamador libera com `fila_destruir`.
- **Invariantes:** estabelece as invariantes da fila vazia.
- **Testes:** `tests/test_fila.c`; M08 (`fifo`, `propriedade`).

### `fila_enfileirar` — M08
- **Assinatura:** `int fila_enfileirar(t_fila *fila, void *carga);`
- **Pré-condições:** `fila != NULL` (`NULL` é tolerado e vira falha). `carga` não nula e válida enquanto estiver na fila.
- **Pós-condições:** em sucesso, a carga é o novo último elemento e o tamanho aumenta em 1. Em falha, a fila fica inalterada.
- **Retorno:** `1` sucesso; `0` se `fila == NULL` ou se faltar memória. Delega a `lse_inserir_fim`. Custo O(1), graças ao ponteiro `fim` da LSE.
- **Memória:** aloca um nó; não copia a carga, e o chamador continua dono dela.
- **Invariantes:** preserva todas.
- **Testes:** `tests/test_fila.c`; M08 (`fifo`, `propriedade`).

### `fila_desenfileirar` — M08
- **Assinatura:** `void *fila_desenfileirar(t_fila *fila);`
- **Pré-condições:** nenhuma (`NULL` e fila vazia são tolerados).
- **Pós-condições:** se havia elementos, o da frente é removido e o tamanho diminui em 1. Em fila vazia ou `NULL`, nada muda.
- **Retorno:** carga da frente; `NULL` se a fila estiver vazia ou for `NULL`. Delega a `lse_remover_inicio`. Custo O(1).
- **Memória:** libera **somente o nó**. A carga é devolvida **sem ser liberada**, e a posse passa ao chamador.
- **Invariantes:** preserva todas; ao remover o último elemento, a fila volta ao estado de vazia (e o `fim` da lista volta a `NULL`).
- **Testes:** `tests/test_fila.c`; M08 (`fifo`, `propriedade`).

### `fila_frente` — M08
- **Assinatura:** `void *fila_frente(const t_fila *fila);`
- **Pré-condições:** nenhuma (`NULL` e fila vazia são tolerados).
- **Pós-condições:** fila inalterada; a frente **não** é removida.
- **Retorno:** carga da frente; `NULL` se a fila estiver vazia ou for `NULL`. Delega a `lse_primeiro`. Custo O(1).
- **Memória:** nenhuma; a posse da carga não muda.
- **Invariantes:** apenas lê.
- **Testes:** M08 (`fifo`: duas consultas seguidas devolvem a mesma carga; fila vazia; fila `NULL`).

### `fila_destruir` — M08
- **Assinatura:** `void fila_destruir(t_fila *fila, void (*destruir_carga)(void *));`
- **Pré-condições:** `fila` pode ser `NULL` (nada acontece) e não pode ser usada depois da chamada. `destruir_carga` pode ser `NULL`.
- **Pós-condições:** todos os nós, a lista e o objeto fila são liberados. Com `destruir_carga != NULL`, ele é chamado **uma vez por carga ainda na fila**; cargas já desenfileiradas não são afetadas. Com `destruir_carga == NULL`, as cargas ficam intactas (referências emprestadas, como as músicas da biblioteca).
- **Retorno:** `void`. Repassa o callback a `lse_destruir`. Custo O(n), desconsiderando o custo do callback.
- **Memória:** libera nós, lista e fila sempre; libera cargas só via callback.
- **Invariantes:** a fila deixa de existir.
- **Testes:** `tests/test_fila.c`; M08 (`fifo`, com `NULL`; `propriedade`, com callback).

---

## Persistência da biblioteca — M10

Módulo `persistencia` (`persistencia.h`/`persistencia.c`). Usa só a interface pública da LSE e de `t_musica`.

**Formato:** texto, uma música por linha, na ordem da lista, com quatro campos separados por `;`: `id;titulo;artista;duracao`.
- `titulo` e `artista`: 1 a 79 bytes, sem `;`, CR, LF ou NUL.
- `id` e `duracao`: inteiros decimais na faixa de `int` (com sinal opcional); `duracao >= 0`.
- IDs **podem se repetir**, e a ordem e as duplicatas são preservadas.
- Arquivo de zero bytes representa biblioteca vazia. Linhas de até 255 bytes; CRLF, LF e falta de quebra final são aceitos.
- Sem cabeçalho, sem versão e sem escape de `;`.

### `biblioteca_salvar` — M10
- **Assinatura:** `int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);`
- **Pré-condições:** `biblioteca` e `caminho` não nulos, caminho não vazio; todas as cargas são `t_musica` válidas.
- **Pós-condições:** o arquivo contém uma linha por música, na ordem da lista. A lista e as músicas não são modificadas. **Todos os registros são validados antes de abrir o arquivo**, então um registro inválido não altera o arquivo existente.
- **Retorno:** `1` se todas as escritas e o `fclose` tiverem sucesso; `0` em argumento `NULL`, caminho vazio, registro inválido ou erro de E/S.
- **Memória:** não aloca estruturas que sobrevivam à chamada; só abre e fecha o arquivo.
- **Invariantes:** a biblioteca fica intacta. Limitação: um erro de E/S no meio da gravação pode deixar o arquivo parcial (gravar em arquivo temporário e renomear não foi implementado).
- **Testes:** M10 (`test_m10`) e `tests/test_persistencia.c`.

### `biblioteca_carregar` — M10
- **Assinatura:** `t_lse *biblioteca_carregar(const char *caminho);`
- **Pré-condições:** nenhuma (`NULL` e caminho inexistente viram falha).
- **Pós-condições:** devolve uma lista nova com as músicas na ordem do arquivo, duplicatas incluídas. Em qualquer erro nada vaza: lista parcial e arquivo são liberados.
- **Retorno:** a lista (vazia, se o arquivo tem zero bytes) ou `NULL` em falha. Falham: arquivo inexistente ou ilegível, linha em branco, campo ausente ou extra, texto vazio ou com mais de 79 bytes, número inválido ou fora da faixa de `int`, duração negativa, linha com mais de 255 bytes, NUL embutido e erro de leitura.
- **Memória:** aloca a lista e cada `t_musica`. O chamador é dono do resultado e libera com `lse_destruir(lista, musica_destruir)`.
- **Invariantes:** a lista devolvida respeita as invariantes da LSE.
- **Testes:** M10 (`test_m10`) e `tests/test_persistencia.c`; M11 (`test_m11`).

---

## Sessão e aplicação — M11

`t_sessao` (em `miniplayer.h`/`miniplayer.c`) é opaca e **não é um TAD novo de dados**: agrupa a biblioteca (`t_lse` de `t_musica *`) e um `t_player`. A sessão é dona da biblioteca, das músicas e do player. O player só empresta referências.

## Invariantes da sessão
- A biblioteca é dona das músicas; o player nunca as libera.
- O player é sempre destruído **antes** da biblioteca.
- Cadastros pelo menu nunca criam ID repetido; duplicatas só vêm de arquivo carregado.
- `sessao_carregar` ou troca tudo ou não muda nada.
- Fila, histórico e música atual não são persistidos: após carregar, o player é novo e vazio.

### `sessao_criar` / `sessao_destruir` — M11
- **Assinaturas:** `t_sessao *sessao_criar(void);` e `void sessao_destruir(t_sessao *s);`
- **Pós-condições:** `sessao_criar` devolve sessão com biblioteca e player vazios (`NULL` em falha, liberando o que já alocou). `sessao_destruir` destrói o player, depois a biblioteca com `musica_destruir`, depois a sessão. Aceita `NULL`.
- **Memória:** o chamador libera com `sessao_destruir`.
- **Testes:** M11 (`test_app_m11`, sanitizadores).

### `sessao_cadastrar` — M11
- **Assinatura:** `t_sessao_status sessao_cadastrar(t_sessao *s, int id, const char *titulo, const char *artista, int duracao);`
- **Pré-condições:** `titulo` e `artista` com 1 a 79 bytes, sem `;`, CR ou LF; `duracao >= 0`; `id` ainda não usado na biblioteca.
- **Pós-condições:** em sucesso, a música é criada e inserida no **fim** da biblioteca, e a sessão passa a ter alterações não salvas. Em erro, nada muda.
- **Retorno:** `SESSAO_OK`, `SESSAO_ERRO_ARGUMENTO` (texto ou duração inválidos), `SESSAO_ERRO_ID_DUPLICADO` ou `SESSAO_ERRO_MEMORIA`.
- **Memória:** aloca a música, que passa a pertencer à biblioteca.
- **Testes:** M11 (`test_app_m11`: limites de 79 e 80 caracteres, duração negativa, ID duplicado).

### Consultas — M11
| Função | Retorno | Observações |
|---|---|---|
| `sessao_total(s)` | número de músicas | 0 se `s == NULL` |
| `sessao_musica_na_posicao(s, pos)` | música na posição `pos` (a partir de 1) ou `NULL` | a posição é a chave que distingue IDs duplicados |
| `sessao_listar(s, out)` | linhas impressas | mostra posição, id, título, artista e duração |
| `sessao_buscar_id(s, id, out)` | quantas músicas têm esse id | imprime todas as ocorrências, com as posições |
| `sessao_alterada(s)` | 1 se há cadastros não salvos | volta a 0 ao salvar ou carregar |
| `sessao_player(s)` | player da sessão | referência emprestada; **deixa de valer depois de um `sessao_carregar` bem-sucedido**, pois o player é trocado |

Nenhuma delas altera a biblioteca. Testes: M11 (`test_app_m11`).

### `sessao_salvar` — M11
- **Assinatura:** `int sessao_salvar(t_sessao *s, const char *caminho);`
- **Pós-condições:** grava a biblioteca com `biblioteca_salvar`. Fila e histórico não são gravados. Em sucesso, a sessão deixa de ter alterações não salvas.
- **Retorno:** `1` sucesso; `0` em erro (a sessão fica intacta).
- **Testes:** M11 (`test_m11`, `test_app_m11`).

### `sessao_carregar` — M11
- **Assinatura:** `int sessao_carregar(t_sessao *s, const char *caminho);`
- **Pré-condições:** `s != NULL`.
- **Pós-condições:** primeiro prepara **tudo o que é novo**: a biblioteca (`biblioteca_carregar`) e um player vazio. Só depois destrói o player antigo e, em seguida, a biblioteca antiga, e instala os novos. Em qualquer falha a sessão permanece **exatamente como estava**, incluindo biblioteca, música atual e fila.
- **Retorno:** `1` sucesso; `0` em arquivo ausente ou inválido, falta de memória ou `s == NULL`.
- **Memória:** libera as músicas antigas; as novas pertencem à nova biblioteca. Referências antigas do player deixam de existir junto com ele.
- **Invariantes:** player destruído antes da biblioteca.
- **Testes:** M11 (`test_m11`, `test_app_m11`: arquivo inválido preserva a sessão, IDs duplicados vindos de arquivo).

### Menu (`miniplayer_executar`, `miniplayer_executar_ex`) — M11
- Lê comandos de um `FILE *` e termina na opção 0 ou em EOF. Retorna `0` em sucesso e `1` se não conseguir criar a sessão.
- Entradas inválidas (texto no lugar de número, opção desconhecida, posição inexistente, linha longa) geram mensagem e **não encerram o programa**. CRLF é aceito.
- Ao sair com cadastros não salvos, avisa.
- Com `modo_roteiro != 0` (opção `--roteiro` do programa), repete cada linha lida e mostra o menu uma única vez, para demonstrações por arquivo de comandos.
- Seleciona e enfileira músicas pela **posição** na biblioteca. Não oferece exclusão.
- **Testes:** M11 (`test_app_m11`).