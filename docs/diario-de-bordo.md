# Diário de bordo
## Missão M01 — 11/11

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**  
  Substituir os stubs de `src/musica.c` por uma implementação do TAD `t_musica`: alocar com `malloc`, preencher os campos (id, título, artista, duração) e liberar com `free`.

- **O que implementamos:**
  1. `musica_criar`: aloca um `t_musica` com `malloc` e copia id, título, artista e duração. Na versão original, título e artista eram copiados com `strcpy`, sem limite de tamanho e sem tratar `NULL` nem falha de `malloc` (ver Problema encontrado, item 3).
  2. `musica_destruir`: valida a carga com `assert` e libera a memória com `free`.
  3. No kit inicial, as duas funções eram stubs (`musica_criar` devolvia `NULL`). Os arquivos `include/musica.h` e `tests/test_musica.c` não foram alterados.

- **Decisão técnica e justificativa:**  
  A assinatura `musica_destruir(void *carga)` foi mantida, para poder ser usada depois como callback de `lse_destruir`.

  A música é alocada no heap e devolvida por ponteiro, de modo que fila, histórico e lista possam apenas referenciá-la (a biblioteca é a dona).

  A cópia segura das strings só foi feita numa revisão posterior: função auxiliar `copiar_texto` com `strncpy` mais terminador `'\0'` explícito, porque `strcpy` estoura os vetores `titulo[80]` e `artista[80]` com textos grandes. Textos maiores são truncados em 79 bytes, e `musica_criar` passou a devolver `NULL` se `titulo` ou `artista` forem `NULL` ou se o `malloc` falhar.

- **Problema encontrado e solução:**

  A primeira versão do `musica.c` não compilava:

  1. `musica_criar` chamava `imprimir_musica(nova)`, função que não existe no projeto (`undefined reference to 'imprimir_musica'`). **Solução:** a chamada foi removida.
  2. `musica_destruir` usava `assert` sem `#include <assert.h>`. **Solução:** o include foi adicionado.
  3. A versão original copiava título e artista com `strcpy`, sem limite: textos com mais de 79 bytes estouravam os vetores, e `titulo`/`artista` `NULL` causavam falha de segmentação. O `test_musica` do kit só cobre o caso feliz e não detectava o problema. **Solução (revisão posterior, registrada no relatório de testes, Erro 01):** `copiar_texto` com `strncpy` e terminador explícito, rejeição de `NULL` e de falha de `malloc`, e remoção das linhas sem efeito (`(int)id;` etc.) que geravam avisos com `-Wextra`.

- **Evidências de testes:**

  - **Kit original:** `test_musica` falha com `Assertion 'm != NULL' failed`, como esperado para o stub.
  - **Depois:** `test_musica: OK`.
  - **Teste extra de limites** (feito à parte, na revisão que corrigiu o item 3, com AddressSanitizer e UBSan, sem erros): título e artista com 199 caracteres ficam truncados em 79 bytes, e `musica_criar(3, NULL, "x", 1)` devolve `NULL`. Esse teste não foi versionado; os limites de 79/80 bytes são cobertos hoje por `tests/test_persistencia.c` e `tests/test_app_m11.c`.

- **Próxima ação:**  
  Seguir para a M02: definir contratos do TAD lista e implementar `lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir`.

---
## Missão M02 — 13/11

- **Integrantes e papéis:**
  - DAVI TELES DE MORAES — CODIFICAÇÃO
  - SEBASTIAN LIMA GUEDES — REVISÃO

- **Objetivo:**
  Implementar em `src/lse.c` a criação de lista vazia, as consultas (`lse_tamanho`, `lse_primeiro`) e a destruição de lista, sem substituir o código da M01, e documentar contratos e invariantes da LSE.

- **O que implementamos:**
  1. `lse_criar`: aloca `t_lse` com `malloc`, inicializa `inicio = NULL` e `tamanho = 0`, e devolve `NULL` se a alocação falhar.
  2. `lse_tamanho`: devolve `l->tamanho` (0 para lista recém-criada).
  3. `lse_primeiro`: devolve a carga do primeiro nó ou `NULL` se a lista estiver vazia.
  4. `lse_destruir`: percorre os nós, libera cada um e depois libera a lista; o callback de destruição de carga é opcional.
  5. Em `include/lse.h`, removemos a definição de `struct lse` e de `t_elem`, mantendo só `typedef struct lse t_lse;`.

- **Decisão técnica e justificativa:**
  O `t_lse` é tipo opaco: a definição da struct e de `t_elem` fica só em `lse.c`, então a aplicação não enxerga nós nem campos. A carga é `void *`, e a lista não depende de `t_musica`. A lista possui os nós, mas não as cargas, a menos que `lse_destruir` receba um callback. Para `lista == NULL`, `lse_tamanho` e `lse_primeiro` falham por `assert` (violação de pré-condição), enquanto `lse_destruir(NULL, ...)` não faz nada.

- **Problema encontrado e solução:**
  1. A compilação falhava com `error: redefinition of 'struct lse'`, porque a struct estava definida em `lse.h` e de novo em `lse.c`. Isso também quebrava o tipo opaco. **Solução:** removemos a definição do `.h`.
  2. `lse_destruir` chamava `destruir(...)` sem checar se era `NULL`, então `lse_destruir(l, NULL)` travava. O problema foi detectado pelos testes da M03 (T16a no relatório de testes) e corrigido chamando o callback só se ele não for `NULL`.
    
- **Evidências de testes:**
  - **Antes:** `make -f missoes/M02/Makefile.incremental test_m02` falhava na compilação (`redefinition of 'struct lse'`).
  - **Depois:** o teste compila e imprime `M02: teste de contrato passou.`
  - Rodamos também com AddressSanitizer e UBSan, sem erros ou vazamentos.
- **Próxima ação:**
  M03: implementar `lse_inserir_inicio` e `lse_percorrer` e rodar `test_m03`.

---

## Missão M03 — 16/11

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**
  Implementar a construção e o percurso da lista: `lse_inserir_inicio`, `lse_percorrer` e `lse_destruir` com callback opcional, mantendo `t_elem` privado em `lse.c`.

- **O que implementamos:**
  1. `criar_elem_lse`: função auxiliar (`static`) que aloca um nó com `malloc`, guarda a carga e devolve `NULL` se a alocação falhar.
  2. `lse_inserir_inicio`: cria o nó, aponta-o para o antigo primeiro, atualiza `inicio` e incrementa `tamanho`. Retorna 1 no sucesso e 0 se `lista == NULL` ou se faltar memória.
  3. `lse_percorrer`: visita os nós do início ao fim chamando `cb_visitar(carga)`; não faz nada se a lista ou o callback forem `NULL`.
  4. `lse_destruir` (feita na M02) já libera todos os nós e chama o callback, se existir, uma vez por carga.
  5. `t_lse_visitar` e `lse_percorrer` já estavam declarados no `lse.h`, então o cabeçalho não precisou mudar.
  6. Escrevemos os testes em `missoes/M03/test_m03.c`, que no kit eram um esqueleto com `assert(1==0)`.

- **Decisão técnica e justificativa:**
  O percurso usa callback para que a lista não conheça o tipo da carga e `t_elem` continue privado. Decidimos **permitir carga `NULL`** em `lse_inserir_inicio`, como o enunciado permite, porque um nó ainda é um nó; essa decisão cria uma ambiguidade em buscas e remoções, que tratamos na M04. **Quem libera o quê:** a lista libera os nós; a carga é liberada por quem a alocou, ou pelo callback passado a `lse_destruir`.

- **Problema encontrado e solução:**
  1. `criar_elem_lse` fazia `t_elem *novo = (sizeof(t_elem));`, atribuindo um número a um ponteiro, sem `malloc`. **Solução:** `malloc(sizeof(t_elem))` com verificação de `NULL`.
  2. `lse_inserir_inicio` chamava `lse_criar()` (que cria uma *lista*) em vez de criar um nó, e ignorava a carga recebida. **Solução:** usar `criar_elem_lse(carga)` e religar `novo->prox = lista->inicio`.


- **Evidências de testes:**
  - **Antes:** `make -f missoes/M03/Makefile.incremental test_m03` falhava na compilação (`redefinition of 'struct lse'`, corrigido na M02). Depois disso, o esqueleto do kit falhava de propósito com `assert(1==0)`.
  - **Depois:** `M03: todos os testes passaram.`
  - Testes cobertos: lista vazia (tamanho 0, primeiro `NULL`, percurso sem visitas), um elemento, três elementos em ordem inversa à inserção, carga `int` e carga em struct semelhante a `t_musica` em listas separadas, destruição sem callback e com callback (chamado 3 vezes para 3 cargas) e `lse_inserir_inicio(NULL, NULL)`. Carga `NULL`, `lse_percorrer(NULL, ...)` e `lse_percorrer(l, NULL)` foram verificados por inspeção do código, sem caso executável.
  - Regressão: `test_m02` continua passando.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M04: corrigir `lse_remover_inicio` e `lse_remover`, revisar `lse_buscar` e `lse_inserir_fim`, e rodar `test_m04`.

---

## Missão M04 — 20/11 (enunciado em 18/11)

- **Integrantes e papéis:**
  - DAVI TELES DE MORAES — CODIFICAÇÃO
  - SEBASTIAN LIMA GUEDES — REVISÃO

- **Objetivo:**
  Completar as operações de inserção no fim, busca e remoção da lista: `lse_inserir_fim`, `lse_remover_inicio`, `lse_buscar` e `lse_remover`, mantendo a lista genérica (`void *`) e `t_elem` privado em `lse.c`.

- **O que implementamos:**
  1. `lse_inserir_fim`: cria o nó, percorre a cadeia até o último nó e liga o novo ao final; em lista vazia, `inicio` passa a apontar para o novo nó. Incrementa `tamanho`. Retorna 1 no sucesso e 0 se `lista == NULL` ou se faltar memória.
  2. `lse_remover_inicio`: desliga o primeiro nó, avança `inicio`, decrementa `tamanho`, libera só o nó e devolve a carga. Devolve `NULL` se a lista for `NULL` ou estiver vazia.
  3. `lse_buscar`: percorre do início ao fim chamando `comparar(carga, chave)` e devolve a primeira carga para a qual o resultado é 0; devolve `NULL` se não houver, se `lista == NULL` ou se `comparar == NULL`. Não altera a lista.
  4. `lse_remover`: usa um ponteiro para o nó anterior para religar a cadeia (se o removido era o primeiro, avança `inicio`), decrementa `tamanho`, libera só o nó e devolve a carga. Remove apenas a primeira ocorrência.
  5. Completamos `missoes/M04/test_m04.c`, que no kit tinha trechos marcados como "implementar", e acrescentamos os testes de chave duplicada, remoção seguida de reinserção, busca/remoção de `t_musica` por `id` e argumentos inválidos.

- **Decisão técnica e justificativa:**
  O comparador devolve 0 quando a carga casa com a chave, e a chave é opaca para a lista; assim a mesma lista serve a `int` e a `t_musica` sem conhecer o tipo. Em chave duplicada, busca e remoção atuam só na **primeira** ocorrência, do início para o fim. A lista libera apenas o **nó** em `lse_remover` e `lse_remover_inicio`: a carga volta ao chamador, que decide se a destrói. `lse_inserir_fim` é O(n) porque a lista ainda não tem ponteiro `fim` (otimização opcional da M08).

  Sobre a carga `NULL` aceita na M03: `lse_primeiro`, `lse_buscar` e `lse_remover` devolvem `NULL` tanto para "não encontrado" quanto para "encontrado, com carga `NULL`", e só `lse_tamanho` distingue os casos. Documentamos isso nos contratos e os testes de busca e remoção não usam carga `NULL`.

- **Problema encontrado e solução:**
  1. `lse_remover_inicio` devolvia `NULL` em vez da carga do nó removido, então quem chamava perdia a carga. **Solução:** guardar `prim->carga` antes de liberar o nó e devolvê-la. As demais funções (`lse_inserir_fim`, `lse_buscar`, `lse_remover`) foram revisadas contra os contratos, sem correção necessária.
  2. O teste inicializava `t_musica a={11,"A"}`, o que gerava aviso de inicializador incompleto com `-Wextra`. **Solução:** `{11,"A","",0}`, sem alterar nenhuma asserção.

- **Evidências de testes:**
  - **Antes:** o esqueleto do kit tinha trechos "implementar" sem asserções, então não exercitava inserção no fim, remoção nem busca.
  - **Depois:** `make -f missoes/M04/Makefile.incremental test_m04` imprime `M04: todos os testes passaram.`
  - Testes cobertos: inserção no fim em lista vazia e não vazia, busca de primeiro/meio/último e de chave ausente (sem alterar a lista), remoção do meio, do fim, do início e do único elemento, chave inexistente em lista vazia, `lse_remover_inicio` até esvaziar (com dois elementos de mesmo valor), chave duplicada (só a primeira ocorrência), remoção seguida de reinserção, busca e remoção de `t_musica` por `id`, e argumentos inválidos (lista `NULL`, lista vazia, comparador `NULL`).
  - Regressão: `test_m02` e `test_m03` continuam passando.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M05: implementar `lse_inserir_ordenado` (inserção estável, depois dos iguais) e escrever os testes correspondentes.

  ---
## Missão M05 — 23/11

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**
  Implementar em `src/lse.c` a inserção ordenada genérica (`lse_inserir_ordenado`), sem expor `t_elem` e sem alterar o código das missões anteriores.

- **O que implementamos:**
  1. `lse_inserir_ordenado`: cria o nó com `criar_elem_lse` **antes** de mexer na lista; depois percorre com dois ponteiros (`ant` e `atual`), avançando enquanto `comparar(atual->carga, carga) <= 0`. Liga `novo->prox = atual` e, se `ant == NULL`, atualiza `inicio`; senão, `ant->prox = novo`. Incrementa `tamanho`. Retorna 1 no sucesso e 0 se `lista == NULL`, se `comparar == NULL` ou se faltar memória.
  2. Completamos `missoes/M05/test_m05.c`, que no kit tinha `assert(1==0)` e trechos vazios: lista vazia, início, meio e fim, empates estáveis com `musica_t` por `id`, argumentos inválidos e esvaziar/reinserir.
  3. `include/lse.h` não mudou: a assinatura já estava no kit.

- **Decisão técnica e justificativa:**
  O comparador é chamado como `comparar(carga_existente, carga_nova)`, com **duas cargas**. Na busca da M04 o segundo argumento era uma chave, então são usos diferentes do mesmo tipo `t_comparador`. A condição `<= 0` faz o novo elemento entrar **depois** dos iguais, o que garante a estabilidade (ordem de chegada preservada nos empates). Criar o nó antes de religar ponteiros faz com que uma falha de `malloc` deixe a lista intacta. A lista não copia a carga: guarda só o ponteiro. A complexidade é O(n) no tempo (pior caso: inserir no fim) e O(1) no espaço, contra O(1) da inserção no início, porque é preciso percorrer até achar a posição. A lista precisa estar ordenada pelo mesmo critério em todas as inserções; a operação não corrige uma lista desordenada.

- **Problema encontrado e solução:**
  1. No kit, `lse_inserir_ordenado` era um stub que devolvia 0 e o `test_m05.c` falhava de propósito com `assert(1==0)`. **Solução:** implementamos a função e escrevemos as asserções que faltavam, sem alterar nenhuma asserção fornecida.
  2. O enunciado manda usar `make test_m05`, mas o `Makefile` da raiz não inclui os `Makefile.incremental` (`No rule to make target`). **Solução:** usar `make -f missoes/M05/Makefile.incremental test_m05`.

- **Evidências de testes:**
  - **Antes:** o esqueleto do kit falhava com `assert(1==0)`.
  - **Depois:** `M05: todos os testes passaram.`
  - Testes cobertos: lista vazia, início (menor que todos), fim (maior que todos), meio (25 entre 20 e 30, ordem final 10, 20, 25, 30), empates estáveis (5, primeira, segunda, terceira), `lista == NULL`, comparador `NULL` em lista vazia e com 1 elemento (lista não muda) e esvaziar por completo e reinserir 3, 1, 2.
  - Regressão: `test_m03` e `test_m04` continuam passando.

- **Próxima ação:**
  M06: implementar o TAD Pilha por composição com a LSE (`pilha_criar`, `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo`, `pilha_destruir`) e rodar `test_m06`.

---

## Missão M06 — 25/11

- **Integrantes e papéis:**
  - DAVI TELES DE MORAES — CODIFICAÇÃO
  - SEBASTIAN LIMA GUEDES — REVISÃO

- **Objetivo:**
  Implementar em `src/pilha.c` uma pilha genérica LIFO por composição com a LSE, mantendo `struct pilha` privada e sem duplicar código de encadeamento.

- **O que implementamos:**
  1. `pilha_criar`: aloca a pilha, cria a lista com `lse_criar` e, se a lista falhar, libera a pilha antes de devolver `NULL` (sem alocação parcial).
  2. `pilha_empilhar`: delega a `lse_inserir_inicio`. Retorna 1 no sucesso e 0 se a pilha for `NULL` ou se faltar memória.
  3. `pilha_desempilhar`: delega a `lse_remover_inicio`, devolvendo a carga do topo sem liberá-la. Devolve `NULL` se a pilha for `NULL` ou estiver vazia.
  4. `pilha_topo`: delega a `lse_primeiro`, consultando sem remover.
  5. `pilha_destruir`: repassa o callback opcional a `lse_destruir` e libera o objeto pilha. `pilha_destruir(NULL, ...)` não faz nada.
  6. Completamos o `missoes/M06/test_m06.c` e mantivemos o `tests/test_pilha.c` do kit.

- **Decisão técnica e justificativa:**
  A pilha é uma **composição**: `struct pilha { t_lse *lista; };`, com o **topo no início da lista**. Assim empilhar e desempilhar são O(1), porque inserir e remover no início da LSE são O(1). Se o topo fosse o fim, remover custaria O(n), pois a LSE não tem ponteiro para o penúltimo nó. A pilha só usa a interface pública de `lse.h`: não enxerga `t_elem` nem os campos de `t_lse`. **Quem libera o quê:** a pilha não copia cargas, e `pilha_desempilhar` devolve a carga ao chamador. Em `pilha_destruir`, o callback `NULL` libera só nós e a pilha (cargas emprestadas, como as músicas do futuro histórico). Um callback não nulo libera também cada carga restante, desde que ela tenha dono exclusivo. Usamos **cargas não nulas**, porque `NULL` como carga é ambíguo com pilha vazia, a mesma política da LSE (M03/M04); a rejeição não é validada em `pilha_empilhar`, é responsabilidade de quem chama.

- **Problema encontrado e solução:**
  1. Os stubs do kit não faziam alocação, e `pilha.c` precisava de `<stdlib.h>` para `malloc` e `free`. **Solução:** adicionamos o include e implementamos as funções.
  2. Em `pilha_criar`, se `lse_criar` falhasse depois do `malloc` da pilha, o objeto vazava. **Solução:** `free(p)` antes de devolver `NULL`.
  3. Mesmo problema de Makefile da M05: usamos `make -f missoes/M06/Makefile.incremental test_m06`.

- **Evidências de testes:**
  - **Depois:** `M06: todos os testes passaram.` e `test_pilha: OK`.
  - Testes cobertos: pilha recém-criada (topo `NULL`), LIFO com a e b, topo duas vezes sem alterar a pilha, LIFO intercalado (saem b, c, a), reempilhar após esvaziar, duas pilhas independentes, destruição com callback (chamado só para as cargas restantes, `*c` preservado após desempilhar), pilha vazia com callback (não é chamado) e `pilha == NULL` em todas as operações.
  - Regressão: `test_m03`, `test_m04` e `test_m05` continuam passando.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M07: criar `include/player.h` e `src/player.c` com o controlador de navegação (histórico e avanço) usando duas pilhas, e rodar `test_m07`.

---

## Missão M07 — 27/11

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**
  Implementar o controlador de navegação `t_player` (`player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual`, `player_destruir`) com duas instâncias independentes do TAD Pilha, sem violar o encapsulamento.

- **O que implementamos:**
  1. `struct player` privada em `player.c`: `t_musica *atual`, `t_pilha *historico` e `t_pilha *avanco`.
  2. `player_criar`: aloca o controlador, cria as duas pilhas e, se alguma falhar, libera o que já foi alocado antes de devolver `NULL`.
  3. `player_reproduzir`: rejeita `p` ou `m` `NULL`; se `m` for a mesma referência da atual, retorna 1 sem alterar nada (o avanço é preservado). Se houver atual diferente, empilha-a no histórico; só depois seleciona a nova música e esvazia o avanço. A primeira reprodução não empilha `NULL`.
  4. `transferir` (função auxiliar `static`): consulta o topo da origem, empilha a atual no destino e **só então** desempilha a origem e troca a atual. `player_anterior` usa histórico → avanço e `player_avancar` usa avanço → histórico.
  5. `esvaziar`: descarta as referências de uma pilha sem liberar as músicas.
  6. `player_atual` devolve a atual (ou `NULL`), e `player_destruir` libera as duas pilhas com callback `NULL` e o controlador, nunca as músicas.
  7. `include/player.h` com guarda de inclusão e `#include "musica.h"`.

- **Decisão técnica e justificativa:**
  As músicas são **referências emprestadas**: a biblioteca (ou o chamador, nos testes) é a dona, então `pilha_destruir` é sempre chamada com callback `NULL`. Para que a falha de empilhamento não deixe o estado pela metade, a ordem das operações é: consultar o topo, empilhar no destino e só então remover da origem. Se `pilha_empilhar` falhar, nada mudou. Em `player_reproduzir`, a atual é empilhada **antes** de ser trocada pelo mesmo motivo. `player_anterior` e `player_avancar` são O(1); `player_reproduzir` é O(1) mais o custo de esvaziar o avanço, O(k), sendo k o tamanho do avanço. Nunca guardamos `NULL` nas pilhas, o que permite usar `pilha_desempilhar(...) != NULL` como condição de parada em `esvaziar`. A mesma música pode aparecer em posições diferentes do histórico. **Risco conhecido:** se a biblioteca excluir uma música ainda referenciada pelo player, a referência fica pendente; não há proteção nesta missão (exclusão segura fica para missão posterior).

- **Problema encontrado e solução:**
  1. O `player.h` estava em `src/include/`, fora do diretório de interfaces públicas, e a compilação com `-Iinclude` não o encontrava. **Solução:** movemos para `include/player.h`.
  2. Os alvos `make test_m07` e `make test_missoes` do enunciado não existem no `Makefile` da raiz. **Solução:** `make -f missoes/M07/Makefile.incremental test_m07`.
  3. Analisamos por inspeção as falhas de alocação, que o kit não simula: `player_criar` libera o parcial; em `player_reproduzir` e `transferir` a falha de `pilha_empilhar` retorna 0 com o estado anterior intacto.

- **Evidências de testes:**
  - **Depois:** `M07: todos os testes passaram.`
  - Testes cobertos: controlador recém-criado (anterior e avançar retornam 0), primeira reprodução sem empilhar `NULL`, reproduzir A, B, C e voltar até o limite (terceira volta retorna 0), avançar até o fim, reproduzir a mesma referência (retorna 1, avanço preservado), ramificação (voltar e reproduzir D esvazia o avanço, depois volta para B e A), dois controladores independentes, controlador `NULL`, música `NULL` (estado preservado), destruir sem liberar as músicas e criar/destruir sem uso.
  - Regressão: `test_m03` a `test_m06` continuam passando.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M08: implementar o TAD Fila por composição com a LSE e otimizar `lse_inserir_fim` com um ponteiro `fim`.

---

## Missão M08 — 30/11

- **Integrantes e papéis:**
  - DAVI TELES DE MORAES — CODIFICAÇÃO
  - SEBASTIAN LIMA GUEDES — REVISÃO

- **Objetivo:**
  Etapa A: implementar o TAD Fila FIFO por composição com a LSE em `src/fila.c`. Etapa B: acrescentar `t_elem *fim` à representação privada de `struct lse` para que a inserção no final deixe de percorrer a lista, sem mudar nenhuma API.

- **O que implementamos:**
  1. `fila_criar`: aloca a fila, cria a lista e, se a lista falhar, libera a fila antes de devolver `NULL`.
  2. `fila_enfileirar` delega a `lse_inserir_fim`, `fila_desenfileirar` a `lse_remover_inicio`, `fila_frente` a `lse_primeiro` e `fila_destruir` a `lse_destruir` (callback opcional; `NULL` não faz nada).
  3. Em `lse.c`, `struct lse` ganhou `t_elem *fim`, mantido por **todas** as operações que alteram a estrutura:
     - `lse_criar`: `fim = NULL`.
     - `lse_inserir_inicio`: se a lista estava vazia, `fim = novo`.
     - `lse_inserir_fim`: liga direto com `lista->fim->prox = novo` e atualiza `fim`; se vazia, `inicio = novo`.
     - `lse_remover_inicio`: se a lista ficou vazia, `fim = NULL`.
     - `lse_remover`: se o removido era o último (`atual == lista->fim`), `fim = ant` (vira `NULL` quando remove o único).
     - `lse_inserir_ordenado`: se o novo ficou no final (`atual == NULL`), `fim = novo`, inclusive nos empates.
     - `lse_destruir`: não precisou mudar, pois libera tudo a partir de `inicio`.
  4. `criar_elem_lse` passou a ser `static`, para não vazar para fora de `lse.c`.

- **Decisão técnica e justificativa:**
  A fila é composição, como a pilha: `struct fila { t_lse *lista; };`, com a **frente no início** e a **entrada no fim**. Antes da otimização, `lse_inserir_fim` percorria os n nós (O(n)); agora liga o novo nó diretamente ao último, **sem percurso**, e passa a ser O(1), o que torna `fila_enfileirar` O(1). `fila_desenfileirar` e `fila_frente` já eram O(1), e `lse_inserir_ordenado`, `lse_remover` e `lse_destruir` continuam O(n). O custo é um ponteiro a mais por lista, O(1) de espaço. Invariantes mantidos: lista vazia tem `inicio == NULL`, `fim == NULL` e `tamanho == 0`; lista não vazia tem `inicio` e `fim` não nulos e `fim->prox == NULL`; com um nó, `inicio == fim`. A API pública de `lse.h` e os contratos anteriores não mudaram, e a política de carga `NULL` foi mantida (ambígua com fila vazia; os testes usam cargas não nulas e a rejeição é de quem chama, não de `fila_enfileirar`).

- **Problema encontrado e solução:**
  1. A otimização só no `lse_inserir_fim` deixaria `fim` inconsistente nas outras operações. Os casos mais fáceis de esquecer eram remover o último nó (`fim` apontaria para memória liberada) e inserir ordenado no final (`fim` ficaria desatualizado). **Solução:** revisamos todas as operações que alteram a estrutura e tratamos cada uma, como listado acima.
  2. Como `fim` é o ponteiro que sobra em remoções, remover o único elemento precisava zerar `inicio` e `fim` juntos. **Solução:** `lse_remover_inicio` zera `fim` ao esvaziar, e `lse_remover` faz `fim = ant`, que é `NULL` nesse caso.
  3. Mesmo problema de Makefile das missões anteriores: `make -f missoes/M08/Makefile.incremental test_m08`.

- **Evidências de testes:**
  - **Depois:** `M08: testes aprovados` e `test_fila: OK`.
  - Testes cobertos: FIFO (a primeira inserida é a primeira retirada), `fila_frente` sem remover, fila vazia e `NULL` (0 / `NULL`), destruição com e sem callback e sequências mistas da LSE (inserir início/fim/ordenado e remover início/por chave) para detectar erro no ponteiro `fim`.
  - Inspeção do código: `lse_inserir_fim` não tem laço, e o `while` que percorria a lista foi removido.
  - Regressão: `test_m03` a `test_m07` e `test_lse`, `test_pilha` e `test_fila` continuam passando.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M09: integrar a fila ao `t_player` (`player_enfileirar`, `player_proxima`, `player_proximo`) e rodar `test_m09`.

---
---
## Missão M09 — 02/12

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**
  Integrar a fila FIFO da M08 ao controlador `player` da M07: enfileirar músicas, consultar a próxima e tocar a próxima consumindo a fila, sem implementar persistência nem exclusão de músicas. A biblioteca continua sendo a proprietária das músicas; o player só recebe referências.

- **O que implementamos:**
  1. `include/player.h`: acrescentadas as assinaturas `player_enfileirar`, `player_proxima` e `player_proximo`, preservando as operações da M07.
  2. `src/player.c`: `struct player` ganhou `t_fila *fila`; `player_criar` cria a fila (liberando pilhas e controlador se ela falhar) e `player_destruir` destrói a fila com callback `NULL`, sem liberar as músicas.
  3. `player_enfileirar`: rejeita `p` ou `m` `NULL` com retorno 0 e delega a `fila_enfileirar`. Não muda a atual nem as pilhas; duplicatas da mesma referência são permitidas.
  4. `player_proxima`: consulta a frente da fila sem retirar; devolve `NULL` se a fila estiver vazia ou o controlador for `NULL`.
  5. `player_proximo`: consulta a frente, reproduz pelas regras de `player_reproduzir` e **só então** retira a entrada da fila. Se a frente já for a atual, consome a entrada sem mudar histórico nem avanço; se for diferente, a reprodução esvazia o avanço. Fila vazia ou controlador `NULL` retorna 0 sem alteração, e `player_anterior`/`player_avancar` continuam navegando pelas pilhas, sem consumir a fila.

- **Decisão técnica e justificativa:**
  O player continua sendo **composição**: duas pilhas (histórico e avanço) e uma fila (próximas), usando só as interfaces públicas de `pilha.h` e `fila.h`. Consultar antes de retirar faz com que uma falha de reprodução (por exemplo, falta de memória ao empilhar a atual no histórico) preserve a fila e o estado anterior. Avançar no histórico não é o mesmo que consumir a fila: são operações diferentes, e a seleção direta por `player_reproduzir` também não consome a fila. Enfileirar e consultar a próxima são O(1), graças ao ponteiro `fim` da M08; `player_proximo` é O(k+1), com k entradas do avanço a limpar quando a música muda. Histórico, avanço e fila nunca armazenam `NULL`.

- **Problema encontrado e solução:**
  1. A integração ficou incompleta nesta missão: o `player.h` declarava as três funções, mas o `player.c` ainda não as implementava. O problema só apareceu ao rodar `make test_missoes` na M10 (`undefined reference to player_proxima, player_proximo, player_enfileirar`). **Solução:** completar a implementação da fila no player, como registrado no item 7 da M10, e incluir `src/fila.c` no `Makefile.incremental` da M07, que deixou de linkar.

- **Evidências de testes:**
  - **Depois:** `make test_m09` imprime `M09: testes aprovados.`
  - Testes cobertos (`integracao` e `limites`): fila vazia (próxima `NULL`, próximo retorna 0), reproduzir A e enfileirar B e C, consultar a próxima sem retirar, próximo/anterior/avançar na sequência da simulação do enunciado, avanço esvaziado ao consumir C, controlador e música `NULL`, duplicatas da mesma referência, consumir a própria atual preservando o avanço, dois controladores independentes e músicas intactas após `player_destruir`.
  - Regressão: `make test_missoes` passa de M03 a M11, incluindo o `test_m09`.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M10: persistir a biblioteca em arquivo textual (`biblioteca_salvar` e `biblioteca_carregar`), sem gravar fila, histórico nem música atual.

## Missão M10 — 04/12

- **Integrantes e papéis:**
  - DAVI TELES DE MORAES — CODIFICAÇÃO
  - SEBASTIAN LIMA GUEDES — REVISÃO

- **Objetivo:**
  Persistir a biblioteca em arquivo textual e reconstruí-la em outra execução, com `biblioteca_salvar` e `biblioteca_carregar` em `src/persistencia.c`, sem gravar ponteiros, nós ou imagens binárias de structs e sem alterar a interface da LSE nem do player. Fila, histórico e música atual **não** são persistidos.

- **O que implementamos:**
  1. `include/persistencia.h`: proteção de inclusão (`#ifndef PERSISTENCIA_H`), `#include "lse.h"` e as duas assinaturas, com o contrato documentado.
  2. Funções de validação compartilhadas (`static`): `texto_valido` (1 a 79 bytes, sem `;`, CR, LF), `musica_valida` e `parse_int` (`strtol` com `errno`, consumo integral, sinal opcional e só dígitos decimais, faixa de `int`).
  3. `biblioteca_salvar`: rejeita argumento `NULL` e caminho vazio; **valida todos os registros com um percurso (`lse_percorrer`) antes de abrir o arquivo**; só então abre com `"w"`, grava `id;titulo;artista;duracao\n` com `fprintf` por um segundo percurso e verifica cada escrita e o `fclose`. Retorna 1 só se tudo der certo.
  4. `biblioteca_carregar`: abre com `"r"`, lê cada linha com `fgetc` (limite de 255 bytes, detecta NUL embutido e linha longa), aceita LF, CRLF e última linha sem quebra, separa exatamente 4 campos sem perder campos vazios, valida e só então chama `musica_criar` e `lse_inserir_fim`. Arquivo de zero bytes devolve lista vazia.
  5. Limpeza em falha (função `falhar`): fecha o arquivo e destrói a lista parcial com `musica_destruir`; se `lse_inserir_fim` falhar, destrói antes a música ainda não inserida.
  6. `tests/test_persistencia.c`: teste próprio, exigido pelo enunciado.
  7. Para a regressão fechar, completamos o que faltava da M09 em `src/player.c` (`t_fila *fila`, `player_enfileirar`, `player_proxima`, `player_proximo`) e incluímos `src/fila.c` no `Makefile.incremental` da M07.

- **Decisão técnica e justificativa:**
  - **Formato textual `id;titulo;artista;duracao`, uma música por linha.** Gravar a struct com `fwrite` dependeria de *padding*, tamanho de `int` e *endianness*, e ficaria ilegível. O texto é portátil e fácil de validar. O custo é que título e artista não podem conter `;`, CR, LF ou NUL, e ficam limitados a 79 bytes, que é o limite de `t_musica`.
  - **Validar antes de abrir o arquivo.** Se algum registro for inválido, `biblioteca_salvar` devolve 0 sem tocar no arquivo existente (abrir com `"w"` já apagaria o conteúdo). Assim, tudo que foi salvo pode ser lido de volta, e nenhum campo é truncado em silêncio.
  - **Contexto privado temporário.** O callback de `lse_percorrer` recebe só a carga, então usamos uma `struct` `static` (com `FILE *` e indicadores de erro), reinicializada a cada chamada. A solução é sequencial, **não reentrante e não thread-safe**; a interface da LSE não mudou.
  - **Propriedade da memória.** `biblioteca_carregar` devolve uma **nova** lista proprietária das músicas (o chamador libera com `lse_destruir(l, musica_destruir)`). `biblioteca_salvar` não modifica a lista nem as músicas.
  - **Integração e propriedade.** A aplicação deve carregar a nova biblioteca **antes** de substituir a antiga (se falhar, biblioteca e player antigos são preservados); se der certo, destrói o player antigo antes de liberar as músicas antigas, porque ele só as referencia. Ao sair: salvar, destruir o player e só depois a biblioteca. Como o projeto ainda não tem menu (M11), essas regras estão documentadas nos contratos e na arquitetura.
  - **Complexidade.** Salvar e carregar são O(n) para n músicas de tamanho limitado, com inserção no fim O(1) graças ao ponteiro `fim` da M08 (sem ele, carregar seria O(n²)), e memória auxiliar O(1) além da lista carregada (buffer de 256 bytes na pilha).
  - **Limpeza em falha.** Toda saída de erro de `biblioteca_carregar` passa por `falhar`, que fecha o arquivo e destrói a lista parcial com `musica_destruir`; por isso um arquivo inválido na linha *k* não deixa as *k−1* músicas anteriores vazando.
  - **Limites do formato.** Sem cabeçalho nem versão; sem escape de `;`; IDs não precisam ser únicos; linhas de até 255 bytes; erro de E/S durante a gravação pode deixar arquivo parcial (a substituição atômica com arquivo temporário e `rename` ficou como extensão opcional).

- **Problema encontrado e solução:**
  1. O `persistencia.h`/`persistencia.c` do repositório eram rascunhos que não compilavam: sem proteção de inclusão, `#include <lse.h>` (em vez de aspas), `biblioteca_salvar` com assinatura diferente do header (sem `const`), `malloc` sem `<stdlib.h>` e atribuição `*biblioteca = ...` em tipo opaco, que a própria `lse.h` não deixa. **Solução:** reescrevemos os dois arquivos a partir do contrato do enunciado.
  2. Ao rodar `make test_missoes`, o `test_m09` não linkava (`undefined reference to player_proxima, player_proximo, player_enfileirar`): o `player.h` declarava as funções, mas `player.c` não as implementava. **Solução:** implementamos a fila no player (`player_proximo` consulta a frente, reproduz e só então retira, para a falha não perder a entrada).
  3. Com o player usando a fila, o `test_m07` deixou de linkar (`undefined reference to fila_*`), pois o Makefile da M07 não listava `fila.c`. **Solução:** acrescentamos `src/fila.c` ao alvo.
  4. Ao contrário das missões anteriores, `make test_m10` e `make test_missoes` funcionaram pelo `Makefile` da raiz, pois ele já inclui os `Makefile.incremental`.

- **Evidências de testes:**
  - **Antes:** `make test_m10` não compilava (rascunho de `persistencia`).
  - **Depois:** `make test_m10` imprime `M10: testes passaram`; o teste próprio imprime `M10 (teste próprio): todos os testes passaram.`
  - Testes do kit: lista vazia (salvar gera arquivo vazio e carregar devolve lista vazia), 3 músicas com duplicata (primeira linha `1;Aquarela;Toquinho;240`), recarga com ordem e campos preservados, CRLF/LF/sem quebra final, 9 arquivos inválidos (duração negativa, id não numérico, título vazio, campo extra, campo ausente, número fora da faixa, linha em branco, erro na 2ª linha, `1x`), linha com 300 bytes, NUL embutido, salvar com `;` no título (arquivo antigo preservado) e argumentos `NULL`/arquivo inexistente.
  - **Teste próprio** (`tests/test_persistencia.c`): título e artista com 79 bytes (aceito, sem truncar) e 80 bytes (rejeitado); ids `-5`, `+7`, `INT_MIN`, `INT_MAX` e duração `INT_MAX`/`0`; `2147483648`, `-2147483649`, espaço no número, `+` sozinho, campo vazio; `\n` sozinho, `\r\r\n`, falha na 3ª de 4 linhas e linha truncada; salvar com duração negativa e com carga `NULL` (arquivo antigo preservado); caminho vazio e diretório inexistente; *round-trip* de 6 músicas (ids repetidos, extremos de `int`, acentos UTF-8) com cargas distintas e regravação da lista carregada.
  - **Salvar e carregar:** o `test_m10` grava a biblioteca, destrói a lista e a reconstrói do arquivo, conferindo ordem e campos.
  - **Regressão:** `make test_missoes` passa de M03 a M10 (`M09: testes aprovados.`, `M10: testes passaram`), e `make test` (musica, lse, pilha, fila) também.
  - **Memória:** `test_m10` e `test_persistencia` executados com AddressSanitizer e UBSan, sem erros nem vazamentos. Os testes não injetam falhas de alocação nem de escrita tardia; a limpeza nesses casos foi verificada por inspeção do caminho de `falhar`.

- **Próxima ação:**
  M11 (07/12): integração e testes finais; apresentação na M12 (09/12).

## Missão M11 — 07/12

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**
  Integrar biblioteca, player e persistência em uma aplicação executável com menu textual, sem criar novos TADs e preservando as interfaces e os contratos das missões M01 a M10.

- **O que implementamos:**
  1. `include/miniplayer.h` e `src/miniplayer.c`: `t_sessao`, que agrupa a biblioteca (LSE de músicas) e o player, com `sessao_criar`, `sessao_destruir`, `sessao_cadastrar`, `sessao_listar`, `sessao_buscar_id`, `sessao_musica_na_posicao`, `sessao_salvar` e `sessao_carregar`.
  2. Menu textual com cadastro, listagem e busca por ID; tocar, consultar a atual, enfileirar, ver e tocar a próxima, anterior e avançar; salvar e carregar a biblioteca.
  3. Leitura de entrada: linha longa é descartada, inteiros são validados com `strtol`, CRLF é aceito, EOF encerra o programa normalmente e há aviso ao sair com cadastros não salvos.
  4. Modo `--roteiro` em `src/main.c`, que repete na saída os comandos lidos de um arquivo e mostra o menu uma única vez.
  5. `tests/test_app_m11.c`: teste próprio, com os alvos `test_app` e `test_app_san` no `Makefile`. O alvo da aplicação passou a ligar todos os módulos.

- **Decisão técnica e justificativa:**
  - **Sessão não é um novo TAD de dados.** Ela só agrupa biblioteca e player, para que a troca dos dois ao carregar um arquivo seja feita de uma vez e possa ser testada.
  - **Propriedade da memória.** A biblioteca é dona das músicas e o player só as referencia, por isso `sessao_destruir` destrói o player antes da biblioteca.
  - **Carregamento seguro.** `sessao_carregar` prepara a nova biblioteca e o novo player antes de substituir os antigos. Em qualquer falha, a sessão permanece intacta.
  - **IDs duplicados.** O cadastro pelo menu rejeita ID repetido. Duplicatas vindas de arquivo são preservadas, como no formato M10, e a música é escolhida pela posição (`#`) na biblioteca.
  - **Sem exclusão de músicas.** A exclusão é opcional na M11, e o player não tem operação para retirar referências da fila e do histórico. Excluir deixaria ponteiros pendentes.
  - **Persistência.** Fila, histórico e música atual não são salvos; após carregar, o player começa vazio.

- **Problema encontrado e solução:**
  1. A biblioteca precisava ser listada e consultada por posição, mas o callback de `lse_percorrer` recebe só a carga. **Solução:** contextos `static` temporários, como em `persistencia.c`, sem mudar a interface da LSE (não reentrante).
  2. IDs repetidos vindos de arquivo não permitem escolher uma música só pelo ID. **Solução:** selecionar e enfileirar pela posição na biblioteca.
  3. Com a entrada redirecionada de um arquivo, os comandos digitados não aparecem na saída. **Solução:** modo `--roteiro`, que ecoa cada linha lida.

- **Evidências de testes:**
  - **Antes:** a aplicação ainda não tinha menu.
  - **Depois:** `make test_m11` imprime `M11: integracao aprovada`; o teste próprio imprime `test_app_m11: OK`.
  - Teste próprio: limites de 79 e 80 caracteres, duração negativa, ID duplicado, posições inválidas, carga inválida preservando a sessão, entradas inválidas no menu, linha longa, CRLF, EOF e modo roteiro.
  - **Duas execuções:** a primeira cadastrou A, B e C e salvou; a segunda carregou as 3 músicas na mesma ordem, com o player vazio. No teste próprio, as duas execuções são duas chamadas de `miniplayer_executar` no mesmo processo (sessões independentes); a demonstração com dois processos é feita pelos roteiros de `docs/roteiro-m11/`.
  - **Arquivo inválido** (`1;A;B;xx`): carga recusada com a mensagem "Sessão preservada"; biblioteca, música atual e fila mantidas.
  - **Regressão:** `make test_missoes` passa de M03 a M11, e `make test` também.
  - **Memória:** `make test_m11_san` e `make test_app_san` (AddressSanitizer e UBSan) sem diagnósticos. Falhas de alocação não foram simuladas.

- **Próxima ação:**
  M12 (09/12): apresentação. Roteiros de `docs/roteiro-m11/` incluídos (`make roteiro_m11` roda as 4 execuções), binários de `build/` retirados do Git (com `.gitignore`) e README, arquitetura, contratos e relatório de testes atualizados até a M11. Falta ensaiar a demonstração.
# Diário de bordo
## Missão M01 — 11/11

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**  
  Substituir os stubs de `src/musica.c` por uma implementação do TAD `t_musica`: alocar com `malloc`, preencher os campos (id, título, artista, duração) e liberar com `free`.

- **O que implementamos:**
  1. `musica_criar`: aloca um `t_musica` com `malloc` e copia id, título, artista e duração. Na versão original, título e artista eram copiados com `strcpy`, sem limite de tamanho e sem tratar `NULL` nem falha de `malloc` (ver Problema encontrado, item 3).
  2. `musica_destruir`: valida a carga com `assert` e libera a memória com `free`.
  3. No kit inicial, as duas funções eram stubs (`musica_criar` devolvia `NULL`). Os arquivos `include/musica.h` e `tests/test_musica.c` não foram alterados.

- **Decisão técnica e justificativa:**  
  A assinatura `musica_destruir(void *carga)` foi mantida, para poder ser usada depois como callback de `lse_destruir`.

  A música é alocada no heap e devolvida por ponteiro, de modo que fila, histórico e lista possam apenas referenciá-la (a biblioteca é a dona).

  A cópia segura das strings só foi feita numa revisão posterior: função auxiliar `copiar_texto` com `strncpy` mais terminador `'\0'` explícito, porque `strcpy` estoura os vetores `titulo[80]` e `artista[80]` com textos grandes. Textos maiores são truncados em 79 bytes, e `musica_criar` passou a devolver `NULL` se `titulo` ou `artista` forem `NULL` ou se o `malloc` falhar.

- **Problema encontrado e solução:**

  A primeira versão do `musica.c` não compilava:

  1. `musica_criar` chamava `imprimir_musica(nova)`, função que não existe no projeto (`undefined reference to 'imprimir_musica'`). **Solução:** a chamada foi removida.
  2. `musica_destruir` usava `assert` sem `#include <assert.h>`. **Solução:** o include foi adicionado.
  3. A versão original copiava título e artista com `strcpy`, sem limite: textos com mais de 79 bytes estouravam os vetores, e `titulo`/`artista` `NULL` causavam falha de segmentação. O `test_musica` do kit só cobre o caso feliz e não detectava o problema. **Solução (revisão posterior, registrada no relatório de testes, Erro 01):** `copiar_texto` com `strncpy` e terminador explícito, rejeição de `NULL` e de falha de `malloc`, e remoção das linhas sem efeito (`(int)id;` etc.) que geravam avisos com `-Wextra`.

- **Evidências de testes:**

  - **Kit original:** `test_musica` falha com `Assertion 'm != NULL' failed`, como esperado para o stub.
  - **Depois:** `test_musica: OK`.
  - **Teste extra de limites** (feito à parte, na revisão que corrigiu o item 3, com AddressSanitizer e UBSan, sem erros): título e artista com 199 caracteres ficam truncados em 79 bytes, e `musica_criar(3, NULL, "x", 1)` devolve `NULL`. Esse teste não foi versionado; os limites de 79/80 bytes são cobertos hoje por `tests/test_persistencia.c` e `tests/test_app_m11.c`.

- **Próxima ação:**  
  Seguir para a M02: definir contratos do TAD lista e implementar `lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir`.

---
## Missão M02 — 13/11

- **Integrantes e papéis:**
  - DAVI TELES DE MORAES — CODIFICAÇÃO
  - SEBASTIAN LIMA GUEDES — REVISÃO

- **Objetivo:**
  Implementar em `src/lse.c` a criação de lista vazia, as consultas (`lse_tamanho`, `lse_primeiro`) e a destruição de lista, sem substituir o código da M01, e documentar contratos e invariantes da LSE.

- **O que implementamos:**
  1. `lse_criar`: aloca `t_lse` com `malloc`, inicializa `inicio = NULL` e `tamanho = 0`, e devolve `NULL` se a alocação falhar.
  2. `lse_tamanho`: devolve `l->tamanho` (0 para lista recém-criada).
  3. `lse_primeiro`: devolve a carga do primeiro nó ou `NULL` se a lista estiver vazia.
  4. `lse_destruir`: percorre os nós, libera cada um e depois libera a lista; o callback de destruição de carga é opcional.
  5. Em `include/lse.h`, removemos a definição de `struct lse` e de `t_elem`, mantendo só `typedef struct lse t_lse;`.

- **Decisão técnica e justificativa:**
  O `t_lse` é tipo opaco: a definição da struct e de `t_elem` fica só em `lse.c`, então a aplicação não enxerga nós nem campos. A carga é `void *`, e a lista não depende de `t_musica`. A lista possui os nós, mas não as cargas, a menos que `lse_destruir` receba um callback. Para `lista == NULL`, `lse_tamanho` e `lse_primeiro` falham por `assert` (violação de pré-condição), enquanto `lse_destruir(NULL, ...)` não faz nada.

- **Problema encontrado e solução:**
  1. A compilação falhava com `error: redefinition of 'struct lse'`, porque a struct estava definida em `lse.h` e de novo em `lse.c`. Isso também quebrava o tipo opaco. **Solução:** removemos a definição do `.h`.
  2. `lse_destruir` chamava `destruir(...)` sem checar se era `NULL`, então `lse_destruir(l, NULL)` travava. O problema foi detectado pelos testes da M03 (T16a no relatório de testes) e corrigido chamando o callback só se ele não for `NULL`.
    
- **Evidências de testes:**
  - **Antes:** `make -f missoes/M02/Makefile.incremental test_m02` falhava na compilação (`redefinition of 'struct lse'`).
  - **Depois:** o teste compila e imprime `M02: teste de contrato passou.`
  - Rodamos também com AddressSanitizer e UBSan, sem erros ou vazamentos.
- **Próxima ação:**
  M03: implementar `lse_inserir_inicio` e `lse_percorrer` e rodar `test_m03`.

---

## Missão M03 — 16/11

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**
  Implementar a construção e o percurso da lista: `lse_inserir_inicio`, `lse_percorrer` e `lse_destruir` com callback opcional, mantendo `t_elem` privado em `lse.c`.

- **O que implementamos:**
  1. `criar_elem_lse`: função auxiliar (`static`) que aloca um nó com `malloc`, guarda a carga e devolve `NULL` se a alocação falhar.
  2. `lse_inserir_inicio`: cria o nó, aponta-o para o antigo primeiro, atualiza `inicio` e incrementa `tamanho`. Retorna 1 no sucesso e 0 se `lista == NULL` ou se faltar memória.
  3. `lse_percorrer`: visita os nós do início ao fim chamando `cb_visitar(carga)`; não faz nada se a lista ou o callback forem `NULL`.
  4. `lse_destruir` (feita na M02) já libera todos os nós e chama o callback, se existir, uma vez por carga.
  5. `t_lse_visitar` e `lse_percorrer` já estavam declarados no `lse.h`, então o cabeçalho não precisou mudar.
  6. Escrevemos os testes em `missoes/M03/test_m03.c`, que no kit eram um esqueleto com `assert(1==0)`.

- **Decisão técnica e justificativa:**
  O percurso usa callback para que a lista não conheça o tipo da carga e `t_elem` continue privado. Decidimos **permitir carga `NULL`** em `lse_inserir_inicio`, como o enunciado permite, porque um nó ainda é um nó; essa decisão cria uma ambiguidade em buscas e remoções, que tratamos na M04. **Quem libera o quê:** a lista libera os nós; a carga é liberada por quem a alocou, ou pelo callback passado a `lse_destruir`.

- **Problema encontrado e solução:**
  1. `criar_elem_lse` fazia `t_elem *novo = (sizeof(t_elem));`, atribuindo um número a um ponteiro, sem `malloc`. **Solução:** `malloc(sizeof(t_elem))` com verificação de `NULL`.
  2. `lse_inserir_inicio` chamava `lse_criar()` (que cria uma *lista*) em vez de criar um nó, e ignorava a carga recebida. **Solução:** usar `criar_elem_lse(carga)` e religar `novo->prox = lista->inicio`.


- **Evidências de testes:**
  - **Antes:** `make -f missoes/M03/Makefile.incremental test_m03` falhava na compilação (`redefinition of 'struct lse'`, corrigido na M02). Depois disso, o esqueleto do kit falhava de propósito com `assert(1==0)`.
  - **Depois:** `M03: todos os testes passaram.`
  - Testes cobertos: lista vazia (tamanho 0, primeiro `NULL`, percurso sem visitas), um elemento, três elementos em ordem inversa à inserção, carga `int` e carga em struct semelhante a `t_musica` em listas separadas, destruição sem callback e com callback (chamado 3 vezes para 3 cargas) e `lse_inserir_inicio(NULL, NULL)`. Carga `NULL`, `lse_percorrer(NULL, ...)` e `lse_percorrer(l, NULL)` foram verificados por inspeção do código, sem caso executável.
  - Regressão: `test_m02` continua passando.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M04: corrigir `lse_remover_inicio` e `lse_remover`, revisar `lse_buscar` e `lse_inserir_fim`, e rodar `test_m04`.

---

## Missão M04 — 20/11 (enunciado em 18/11)

- **Integrantes e papéis:**
  - DAVI TELES DE MORAES — CODIFICAÇÃO
  - SEBASTIAN LIMA GUEDES — REVISÃO

- **Objetivo:**
  Completar as operações de inserção no fim, busca e remoção da lista: `lse_inserir_fim`, `lse_remover_inicio`, `lse_buscar` e `lse_remover`, mantendo a lista genérica (`void *`) e `t_elem` privado em `lse.c`.

- **O que implementamos:**
  1. `lse_inserir_fim`: cria o nó, percorre a cadeia até o último nó e liga o novo ao final; em lista vazia, `inicio` passa a apontar para o novo nó. Incrementa `tamanho`. Retorna 1 no sucesso e 0 se `lista == NULL` ou se faltar memória.
  2. `lse_remover_inicio`: desliga o primeiro nó, avança `inicio`, decrementa `tamanho`, libera só o nó e devolve a carga. Devolve `NULL` se a lista for `NULL` ou estiver vazia.
  3. `lse_buscar`: percorre do início ao fim chamando `comparar(carga, chave)` e devolve a primeira carga para a qual o resultado é 0; devolve `NULL` se não houver, se `lista == NULL` ou se `comparar == NULL`. Não altera a lista.
  4. `lse_remover`: usa um ponteiro para o nó anterior para religar a cadeia (se o removido era o primeiro, avança `inicio`), decrementa `tamanho`, libera só o nó e devolve a carga. Remove apenas a primeira ocorrência.
  5. Completamos `missoes/M04/test_m04.c`, que no kit tinha trechos marcados como "implementar", e acrescentamos os testes de chave duplicada, remoção seguida de reinserção, busca/remoção de `t_musica` por `id` e argumentos inválidos.

- **Decisão técnica e justificativa:**
  O comparador devolve 0 quando a carga casa com a chave, e a chave é opaca para a lista; assim a mesma lista serve a `int` e a `t_musica` sem conhecer o tipo. Em chave duplicada, busca e remoção atuam só na **primeira** ocorrência, do início para o fim. A lista libera apenas o **nó** em `lse_remover` e `lse_remover_inicio`: a carga volta ao chamador, que decide se a destrói. `lse_inserir_fim` é O(n) porque a lista ainda não tem ponteiro `fim` (otimização opcional da M08).

  Sobre a carga `NULL` aceita na M03: `lse_primeiro`, `lse_buscar` e `lse_remover` devolvem `NULL` tanto para "não encontrado" quanto para "encontrado, com carga `NULL`", e só `lse_tamanho` distingue os casos. Documentamos isso nos contratos e os testes de busca e remoção não usam carga `NULL`.

- **Problema encontrado e solução:**
  1. `lse_remover_inicio` devolvia `NULL` em vez da carga do nó removido, então quem chamava perdia a carga. **Solução:** guardar `prim->carga` antes de liberar o nó e devolvê-la. As demais funções (`lse_inserir_fim`, `lse_buscar`, `lse_remover`) foram revisadas contra os contratos, sem correção necessária.
  2. O teste inicializava `t_musica a={11,"A"}`, o que gerava aviso de inicializador incompleto com `-Wextra`. **Solução:** `{11,"A","",0}`, sem alterar nenhuma asserção.

- **Evidências de testes:**
  - **Antes:** o esqueleto do kit tinha trechos "implementar" sem asserções, então não exercitava inserção no fim, remoção nem busca.
  - **Depois:** `make -f missoes/M04/Makefile.incremental test_m04` imprime `M04: todos os testes passaram.`
  - Testes cobertos: inserção no fim em lista vazia e não vazia, busca de primeiro/meio/último e de chave ausente (sem alterar a lista), remoção do meio, do fim, do início e do único elemento, chave inexistente em lista vazia, `lse_remover_inicio` até esvaziar (com dois elementos de mesmo valor), chave duplicada (só a primeira ocorrência), remoção seguida de reinserção, busca e remoção de `t_musica` por `id`, e argumentos inválidos (lista `NULL`, lista vazia, comparador `NULL`).
  - Regressão: `test_m02` e `test_m03` continuam passando.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M05: implementar `lse_inserir_ordenado` (inserção estável, depois dos iguais) e escrever os testes correspondentes.

  ---
## Missão M05 — 23/11

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**
  Implementar em `src/lse.c` a inserção ordenada genérica (`lse_inserir_ordenado`), sem expor `t_elem` e sem alterar o código das missões anteriores.

- **O que implementamos:**
  1. `lse_inserir_ordenado`: cria o nó com `criar_elem_lse` **antes** de mexer na lista; depois percorre com dois ponteiros (`ant` e `atual`), avançando enquanto `comparar(atual->carga, carga) <= 0`. Liga `novo->prox = atual` e, se `ant == NULL`, atualiza `inicio`; senão, `ant->prox = novo`. Incrementa `tamanho`. Retorna 1 no sucesso e 0 se `lista == NULL`, se `comparar == NULL` ou se faltar memória.
  2. Completamos `missoes/M05/test_m05.c`, que no kit tinha `assert(1==0)` e trechos vazios: lista vazia, início, meio e fim, empates estáveis com `musica_t` por `id`, argumentos inválidos e esvaziar/reinserir.
  3. `include/lse.h` não mudou: a assinatura já estava no kit.

- **Decisão técnica e justificativa:**
  O comparador é chamado como `comparar(carga_existente, carga_nova)`, com **duas cargas**. Na busca da M04 o segundo argumento era uma chave, então são usos diferentes do mesmo tipo `t_comparador`. A condição `<= 0` faz o novo elemento entrar **depois** dos iguais, o que garante a estabilidade (ordem de chegada preservada nos empates). Criar o nó antes de religar ponteiros faz com que uma falha de `malloc` deixe a lista intacta. A lista não copia a carga: guarda só o ponteiro. A complexidade é O(n) no tempo (pior caso: inserir no fim) e O(1) no espaço, contra O(1) da inserção no início, porque é preciso percorrer até achar a posição. A lista precisa estar ordenada pelo mesmo critério em todas as inserções; a operação não corrige uma lista desordenada.

- **Problema encontrado e solução:**
  1. No kit, `lse_inserir_ordenado` era um stub que devolvia 0 e o `test_m05.c` falhava de propósito com `assert(1==0)`. **Solução:** implementamos a função e escrevemos as asserções que faltavam, sem alterar nenhuma asserção fornecida.
  2. O enunciado manda usar `make test_m05`, mas o `Makefile` da raiz não inclui os `Makefile.incremental` (`No rule to make target`). **Solução:** usar `make -f missoes/M05/Makefile.incremental test_m05`.

- **Evidências de testes:**
  - **Antes:** o esqueleto do kit falhava com `assert(1==0)`.
  - **Depois:** `M05: todos os testes passaram.`
  - Testes cobertos: lista vazia, início (menor que todos), fim (maior que todos), meio (25 entre 20 e 30, ordem final 10, 20, 25, 30), empates estáveis (5, primeira, segunda, terceira), `lista == NULL`, comparador `NULL` em lista vazia e com 1 elemento (lista não muda) e esvaziar por completo e reinserir 3, 1, 2.
  - Regressão: `test_m03` e `test_m04` continuam passando.

- **Próxima ação:**
  M06: implementar o TAD Pilha por composição com a LSE (`pilha_criar`, `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo`, `pilha_destruir`) e rodar `test_m06`.

---

## Missão M06 — 25/11

- **Integrantes e papéis:**
  - DAVI TELES DE MORAES — CODIFICAÇÃO
  - SEBASTIAN LIMA GUEDES — REVISÃO

- **Objetivo:**
  Implementar em `src/pilha.c` uma pilha genérica LIFO por composição com a LSE, mantendo `struct pilha` privada e sem duplicar código de encadeamento.

- **O que implementamos:**
  1. `pilha_criar`: aloca a pilha, cria a lista com `lse_criar` e, se a lista falhar, libera a pilha antes de devolver `NULL` (sem alocação parcial).
  2. `pilha_empilhar`: delega a `lse_inserir_inicio`. Retorna 1 no sucesso e 0 se a pilha for `NULL` ou se faltar memória.
  3. `pilha_desempilhar`: delega a `lse_remover_inicio`, devolvendo a carga do topo sem liberá-la. Devolve `NULL` se a pilha for `NULL` ou estiver vazia.
  4. `pilha_topo`: delega a `lse_primeiro`, consultando sem remover.
  5. `pilha_destruir`: repassa o callback opcional a `lse_destruir` e libera o objeto pilha. `pilha_destruir(NULL, ...)` não faz nada.
  6. Completamos o `missoes/M06/test_m06.c` e mantivemos o `tests/test_pilha.c` do kit.

- **Decisão técnica e justificativa:**
  A pilha é uma **composição**: `struct pilha { t_lse *lista; };`, com o **topo no início da lista**. Assim empilhar e desempilhar são O(1), porque inserir e remover no início da LSE são O(1). Se o topo fosse o fim, remover custaria O(n), pois a LSE não tem ponteiro para o penúltimo nó. A pilha só usa a interface pública de `lse.h`: não enxerga `t_elem` nem os campos de `t_lse`. **Quem libera o quê:** a pilha não copia cargas, e `pilha_desempilhar` devolve a carga ao chamador. Em `pilha_destruir`, o callback `NULL` libera só nós e a pilha (cargas emprestadas, como as músicas do futuro histórico). Um callback não nulo libera também cada carga restante, desde que ela tenha dono exclusivo. Usamos **cargas não nulas**, porque `NULL` como carga é ambíguo com pilha vazia, a mesma política da LSE (M03/M04); a rejeição não é validada em `pilha_empilhar`, é responsabilidade de quem chama.

- **Problema encontrado e solução:**
  1. Os stubs do kit não faziam alocação, e `pilha.c` precisava de `<stdlib.h>` para `malloc` e `free`. **Solução:** adicionamos o include e implementamos as funções.
  2. Em `pilha_criar`, se `lse_criar` falhasse depois do `malloc` da pilha, o objeto vazava. **Solução:** `free(p)` antes de devolver `NULL`.
  3. Mesmo problema de Makefile da M05: usamos `make -f missoes/M06/Makefile.incremental test_m06`.

- **Evidências de testes:**
  - **Depois:** `M06: todos os testes passaram.` e `test_pilha: OK`.
  - Testes cobertos: pilha recém-criada (topo `NULL`), LIFO com a e b, topo duas vezes sem alterar a pilha, LIFO intercalado (saem b, c, a), reempilhar após esvaziar, duas pilhas independentes, destruição com callback (chamado só para as cargas restantes, `*c` preservado após desempilhar), pilha vazia com callback (não é chamado) e `pilha == NULL` em todas as operações.
  - Regressão: `test_m03`, `test_m04` e `test_m05` continuam passando.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M07: criar `include/player.h` e `src/player.c` com o controlador de navegação (histórico e avanço) usando duas pilhas, e rodar `test_m07`.

---

## Missão M07 — 27/11

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**
  Implementar o controlador de navegação `t_player` (`player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual`, `player_destruir`) com duas instâncias independentes do TAD Pilha, sem violar o encapsulamento.

- **O que implementamos:**
  1. `struct player` privada em `player.c`: `t_musica *atual`, `t_pilha *historico` e `t_pilha *avanco`.
  2. `player_criar`: aloca o controlador, cria as duas pilhas e, se alguma falhar, libera o que já foi alocado antes de devolver `NULL`.
  3. `player_reproduzir`: rejeita `p` ou `m` `NULL`; se `m` for a mesma referência da atual, retorna 1 sem alterar nada (o avanço é preservado). Se houver atual diferente, empilha-a no histórico; só depois seleciona a nova música e esvazia o avanço. A primeira reprodução não empilha `NULL`.
  4. `transferir` (função auxiliar `static`): consulta o topo da origem, empilha a atual no destino e **só então** desempilha a origem e troca a atual. `player_anterior` usa histórico → avanço e `player_avancar` usa avanço → histórico.
  5. `esvaziar`: descarta as referências de uma pilha sem liberar as músicas.
  6. `player_atual` devolve a atual (ou `NULL`), e `player_destruir` libera as duas pilhas com callback `NULL` e o controlador, nunca as músicas.
  7. `include/player.h` com guarda de inclusão e `#include "musica.h"`.

- **Decisão técnica e justificativa:**
  As músicas são **referências emprestadas**: a biblioteca (ou o chamador, nos testes) é a dona, então `pilha_destruir` é sempre chamada com callback `NULL`. Para que a falha de empilhamento não deixe o estado pela metade, a ordem das operações é: consultar o topo, empilhar no destino e só então remover da origem. Se `pilha_empilhar` falhar, nada mudou. Em `player_reproduzir`, a atual é empilhada **antes** de ser trocada pelo mesmo motivo. `player_anterior` e `player_avancar` são O(1); `player_reproduzir` é O(1) mais o custo de esvaziar o avanço, O(k), sendo k o tamanho do avanço. Nunca guardamos `NULL` nas pilhas, o que permite usar `pilha_desempilhar(...) != NULL` como condição de parada em `esvaziar`. A mesma música pode aparecer em posições diferentes do histórico. **Risco conhecido:** se a biblioteca excluir uma música ainda referenciada pelo player, a referência fica pendente; não há proteção nesta missão (exclusão segura fica para missão posterior).

- **Problema encontrado e solução:**
  1. O `player.h` estava em `src/include/`, fora do diretório de interfaces públicas, e a compilação com `-Iinclude` não o encontrava. **Solução:** movemos para `include/player.h`.
  2. Os alvos `make test_m07` e `make test_missoes` do enunciado não existem no `Makefile` da raiz. **Solução:** `make -f missoes/M07/Makefile.incremental test_m07`.
  3. Analisamos por inspeção as falhas de alocação, que o kit não simula: `player_criar` libera o parcial; em `player_reproduzir` e `transferir` a falha de `pilha_empilhar` retorna 0 com o estado anterior intacto.

- **Evidências de testes:**
  - **Depois:** `M07: todos os testes passaram.`
  - Testes cobertos: controlador recém-criado (anterior e avançar retornam 0), primeira reprodução sem empilhar `NULL`, reproduzir A, B, C e voltar até o limite (terceira volta retorna 0), avançar até o fim, reproduzir a mesma referência (retorna 1, avanço preservado), ramificação (voltar e reproduzir D esvazia o avanço, depois volta para B e A), dois controladores independentes, controlador `NULL`, música `NULL` (estado preservado), destruir sem liberar as músicas e criar/destruir sem uso.
  - Regressão: `test_m03` a `test_m06` continuam passando.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M08: implementar o TAD Fila por composição com a LSE e otimizar `lse_inserir_fim` com um ponteiro `fim`.

---

## Missão M08 — 30/11

- **Integrantes e papéis:**
  - DAVI TELES DE MORAES — CODIFICAÇÃO
  - SEBASTIAN LIMA GUEDES — REVISÃO

- **Objetivo:**
  Etapa A: implementar o TAD Fila FIFO por composição com a LSE em `src/fila.c`. Etapa B: acrescentar `t_elem *fim` à representação privada de `struct lse` para que a inserção no final deixe de percorrer a lista, sem mudar nenhuma API.

- **O que implementamos:**
  1. `fila_criar`: aloca a fila, cria a lista e, se a lista falhar, libera a fila antes de devolver `NULL`.
  2. `fila_enfileirar` delega a `lse_inserir_fim`, `fila_desenfileirar` a `lse_remover_inicio`, `fila_frente` a `lse_primeiro` e `fila_destruir` a `lse_destruir` (callback opcional; `NULL` não faz nada).
  3. Em `lse.c`, `struct lse` ganhou `t_elem *fim`, mantido por **todas** as operações que alteram a estrutura:
     - `lse_criar`: `fim = NULL`.
     - `lse_inserir_inicio`: se a lista estava vazia, `fim = novo`.
     - `lse_inserir_fim`: liga direto com `lista->fim->prox = novo` e atualiza `fim`; se vazia, `inicio = novo`.
     - `lse_remover_inicio`: se a lista ficou vazia, `fim = NULL`.
     - `lse_remover`: se o removido era o último (`atual == lista->fim`), `fim = ant` (vira `NULL` quando remove o único).
     - `lse_inserir_ordenado`: se o novo ficou no final (`atual == NULL`), `fim = novo`, inclusive nos empates.
     - `lse_destruir`: não precisou mudar, pois libera tudo a partir de `inicio`.
  4. `criar_elem_lse` passou a ser `static`, para não vazar para fora de `lse.c`.

- **Decisão técnica e justificativa:**
  A fila é composição, como a pilha: `struct fila { t_lse *lista; };`, com a **frente no início** e a **entrada no fim**. Antes da otimização, `lse_inserir_fim` percorria os n nós (O(n)); agora liga o novo nó diretamente ao último, **sem percurso**, e passa a ser O(1), o que torna `fila_enfileirar` O(1). `fila_desenfileirar` e `fila_frente` já eram O(1), e `lse_inserir_ordenado`, `lse_remover` e `lse_destruir` continuam O(n). O custo é um ponteiro a mais por lista, O(1) de espaço. Invariantes mantidos: lista vazia tem `inicio == NULL`, `fim == NULL` e `tamanho == 0`; lista não vazia tem `inicio` e `fim` não nulos e `fim->prox == NULL`; com um nó, `inicio == fim`. A API pública de `lse.h` e os contratos anteriores não mudaram, e a política de carga `NULL` foi mantida (ambígua com fila vazia; os testes usam cargas não nulas e a rejeição é de quem chama, não de `fila_enfileirar`).

- **Problema encontrado e solução:**
  1. A otimização só no `lse_inserir_fim` deixaria `fim` inconsistente nas outras operações. Os casos mais fáceis de esquecer eram remover o último nó (`fim` apontaria para memória liberada) e inserir ordenado no final (`fim` ficaria desatualizado). **Solução:** revisamos todas as operações que alteram a estrutura e tratamos cada uma, como listado acima.
  2. Como `fim` é o ponteiro que sobra em remoções, remover o único elemento precisava zerar `inicio` e `fim` juntos. **Solução:** `lse_remover_inicio` zera `fim` ao esvaziar, e `lse_remover` faz `fim = ant`, que é `NULL` nesse caso.
  3. Mesmo problema de Makefile das missões anteriores: `make -f missoes/M08/Makefile.incremental test_m08`.

- **Evidências de testes:**
  - **Depois:** `M08: testes aprovados` e `test_fila: OK`.
  - Testes cobertos: FIFO (a primeira inserida é a primeira retirada), `fila_frente` sem remover, fila vazia e `NULL` (0 / `NULL`), destruição com e sem callback e sequências mistas da LSE (inserir início/fim/ordenado e remover início/por chave) para detectar erro no ponteiro `fim`.
  - Inspeção do código: `lse_inserir_fim` não tem laço, e o `while` que percorria a lista foi removido.
  - Regressão: `test_m03` a `test_m07` e `test_lse`, `test_pilha` e `test_fila` continuam passando.
  - Execução com AddressSanitizer e UBSan: sem erros nem vazamentos.

- **Próxima ação:**
  M09: integrar a fila ao `t_player` (`player_enfileirar`, `player_proxima`, `player_proximo`) e rodar `test_m09`.

---
---
## Missão M10 — 04/12

- **Integrantes e papéis:**
  - DAVI TELES DE MORAES — CODIFICAÇÃO
  - SEBASTIAN LIMA GUEDES — REVISÃO

- **Objetivo:**
  Persistir a biblioteca em arquivo textual e reconstruí-la em outra execução, com `biblioteca_salvar` e `biblioteca_carregar` em `src/persistencia.c`, sem gravar ponteiros, nós ou imagens binárias de structs e sem alterar a interface da LSE nem do player. Fila, histórico e música atual **não** são persistidos.

- **O que implementamos:**
  1. `include/persistencia.h`: proteção de inclusão (`#ifndef PERSISTENCIA_H`), `#include "lse.h"` e as duas assinaturas, com o contrato documentado.
  2. Funções de validação compartilhadas (`static`): `texto_valido` (1 a 79 bytes, sem `;`, CR, LF), `musica_valida` e `parse_int` (`strtol` com `errno`, consumo integral, sinal opcional e só dígitos decimais, faixa de `int`).
  3. `biblioteca_salvar`: rejeita argumento `NULL` e caminho vazio; **valida todos os registros com um percurso (`lse_percorrer`) antes de abrir o arquivo**; só então abre com `"w"`, grava `id;titulo;artista;duracao\n` com `fprintf` por um segundo percurso e verifica cada escrita e o `fclose`. Retorna 1 só se tudo der certo.
  4. `biblioteca_carregar`: abre com `"r"`, lê cada linha com `fgetc` (limite de 255 bytes, detecta NUL embutido e linha longa), aceita LF, CRLF e última linha sem quebra, separa exatamente 4 campos sem perder campos vazios, valida e só então chama `musica_criar` e `lse_inserir_fim`. Arquivo de zero bytes devolve lista vazia.
  5. Limpeza em falha (função `falhar`): fecha o arquivo e destrói a lista parcial com `musica_destruir`; se `lse_inserir_fim` falhar, destrói antes a música ainda não inserida.
  6. `tests/test_persistencia.c`: teste próprio, exigido pelo enunciado.
  7. Para a regressão fechar, completamos o que faltava da M09 em `src/player.c` (`t_fila *fila`, `player_enfileirar`, `player_proxima`, `player_proximo`) e incluímos `src/fila.c` no `Makefile.incremental` da M07.

- **Decisão técnica e justificativa:**
  - **Formato textual `id;titulo;artista;duracao`, uma música por linha.** Gravar a struct com `fwrite` dependeria de *padding*, tamanho de `int` e *endianness*, e ficaria ilegível. O texto é portátil e fácil de validar. O custo é que título e artista não podem conter `;`, CR, LF ou NUL, e ficam limitados a 79 bytes, que é o limite de `t_musica`.
  - **Validar antes de abrir o arquivo.** Se algum registro for inválido, `biblioteca_salvar` devolve 0 sem tocar no arquivo existente (abrir com `"w"` já apagaria o conteúdo). Assim, tudo que foi salvo pode ser lido de volta, e nenhum campo é truncado em silêncio.
  - **Contexto privado temporário.** O callback de `lse_percorrer` recebe só a carga, então usamos uma `struct` `static` (com `FILE *` e indicadores de erro), reinicializada a cada chamada. A solução é sequencial, **não reentrante e não thread-safe**; a interface da LSE não mudou.
  - **Propriedade da memória.** `biblioteca_carregar` devolve uma **nova** lista proprietária das músicas (o chamador libera com `lse_destruir(l, musica_destruir)`). `biblioteca_salvar` não modifica a lista nem as músicas.
  - **Integração e propriedade.** A aplicação deve carregar a nova biblioteca **antes** de substituir a antiga (se falhar, biblioteca e player antigos são preservados); se der certo, destrói o player antigo antes de liberar as músicas antigas, porque ele só as referencia. Ao sair: salvar, destruir o player e só depois a biblioteca. Como o projeto ainda não tem menu (M11), essas regras estão documentadas nos contratos e na arquitetura.
  - **Complexidade.** Salvar e carregar são O(n) para n músicas de tamanho limitado, com inserção no fim O(1) graças ao ponteiro `fim` da M08 (sem ele, carregar seria O(n²)), e memória auxiliar O(1) além da lista carregada (buffer de 256 bytes na pilha).
  - **Limpeza em falha.** Toda saída de erro de `biblioteca_carregar` passa por `falhar`, que fecha o arquivo e destrói a lista parcial com `musica_destruir`; por isso um arquivo inválido na linha *k* não deixa as *k−1* músicas anteriores vazando.
  - **Limites do formato.** Sem cabeçalho nem versão; sem escape de `;`; IDs não precisam ser únicos; linhas de até 255 bytes; erro de E/S durante a gravação pode deixar arquivo parcial (a substituição atômica com arquivo temporário e `rename` ficou como extensão opcional).

- **Problema encontrado e solução:**
  1. O `persistencia.h`/`persistencia.c` do repositório eram rascunhos que não compilavam: sem proteção de inclusão, `#include <lse.h>` (em vez de aspas), `biblioteca_salvar` com assinatura diferente do header (sem `const`), `malloc` sem `<stdlib.h>` e atribuição `*biblioteca = ...` em tipo opaco, que a própria `lse.h` não deixa. **Solução:** reescrevemos os dois arquivos a partir do contrato do enunciado.
  2. Ao rodar `make test_missoes`, o `test_m09` não linkava (`undefined reference to player_proxima, player_proximo, player_enfileirar`): o `player.h` declarava as funções, mas `player.c` não as implementava. **Solução:** implementamos a fila no player (`player_proximo` consulta a frente, reproduz e só então retira, para a falha não perder a entrada).
  3. Com o player usando a fila, o `test_m07` deixou de linkar (`undefined reference to fila_*`), pois o Makefile da M07 não listava `fila.c`. **Solução:** acrescentamos `src/fila.c` ao alvo.
  4. Ao contrário das missões anteriores, `make test_m10` e `make test_missoes` funcionaram pelo `Makefile` da raiz, pois ele já inclui os `Makefile.incremental`.

- **Evidências de testes:**
  - **Antes:** `make test_m10` não compilava (rascunho de `persistencia`).
  - **Depois:** `make test_m10` imprime `M10: testes passaram`; o teste próprio imprime `M10 (teste próprio): todos os testes passaram.`
  - Testes do kit: lista vazia (salvar gera arquivo vazio e carregar devolve lista vazia), 3 músicas com duplicata (primeira linha `1;Aquarela;Toquinho;240`), recarga com ordem e campos preservados, CRLF/LF/sem quebra final, 9 arquivos inválidos (duração negativa, id não numérico, título vazio, campo extra, campo ausente, número fora da faixa, linha em branco, erro na 2ª linha, `1x`), linha com 300 bytes, NUL embutido, salvar com `;` no título (arquivo antigo preservado) e argumentos `NULL`/arquivo inexistente.
  - **Teste próprio** (`tests/test_persistencia.c`): título e artista com 79 bytes (aceito, sem truncar) e 80 bytes (rejeitado); ids `-5`, `+7`, `INT_MIN`, `INT_MAX` e duração `INT_MAX`/`0`; `2147483648`, `-2147483649`, espaço no número, `+` sozinho, campo vazio; `\n` sozinho, `\r\r\n`, falha na 3ª de 4 linhas e linha truncada; salvar com duração negativa e com carga `NULL` (arquivo antigo preservado); caminho vazio e diretório inexistente; *round-trip* de 6 músicas (ids repetidos, extremos de `int`, acentos UTF-8) com cargas distintas e regravação da lista carregada.
  - **Salvar e carregar:** o `test_m10` grava a biblioteca, destrói a lista e a reconstrói do arquivo, conferindo ordem e campos.
  - **Regressão:** `make test_missoes` passa de M03 a M10 (`M09: testes aprovados.`, `M10: testes passaram`), e `make test` (musica, lse, pilha, fila) também.
  - **Memória:** `test_m10` e `test_persistencia` executados com AddressSanitizer e UBSan, sem erros nem vazamentos. Os testes não injetam falhas de alocação nem de escrita tardia; a limpeza nesses casos foi verificada por inspeção do caminho de `falhar`.

- **Próxima ação:**
  M11 (07/12): integração e testes finais; apresentação na M12 (09/12).

## Missão M11 — 07/12

- **Integrantes e papéis:**
  - SEBASTIAN LIMA GUEDES — CODIFICAÇÃO
  - DAVI TELES DE MORAES — REVISÃO

- **Objetivo:**
  Integrar biblioteca, player e persistência em uma aplicação executável com menu textual, sem criar novos TADs e preservando as interfaces e os contratos das missões M01 a M10.

- **O que implementamos:**
  1. `include/miniplayer.h` e `src/miniplayer.c`: `t_sessao`, que agrupa a biblioteca (LSE de músicas) e o player, com `sessao_criar`, `sessao_destruir`, `sessao_cadastrar`, `sessao_listar`, `sessao_buscar_id`, `sessao_musica_na_posicao`, `sessao_salvar` e `sessao_carregar`.
  2. Menu textual com cadastro, listagem e busca por ID; tocar, consultar a atual, enfileirar, ver e tocar a próxima, anterior e avançar; salvar e carregar a biblioteca.
  3. Leitura de entrada: linha longa é descartada, inteiros são validados com `strtol`, CRLF é aceito, EOF encerra o programa normalmente e há aviso ao sair com cadastros não salvos.
  4. Modo `--roteiro` em `src/main.c`, que repete na saída os comandos lidos de um arquivo e mostra o menu uma única vez.
  5. `tests/test_app_m11.c`: teste próprio, com os alvos `test_app` e `test_app_san` no `Makefile`. O alvo da aplicação passou a ligar todos os módulos.

- **Decisão técnica e justificativa:**
  - **Sessão não é um novo TAD de dados.** Ela só agrupa biblioteca e player, para que a troca dos dois ao carregar um arquivo seja feita de uma vez e possa ser testada.
  - **Propriedade da memória.** A biblioteca é dona das músicas e o player só as referencia, por isso `sessao_destruir` destrói o player antes da biblioteca.
  - **Carregamento seguro.** `sessao_carregar` prepara a nova biblioteca e o novo player antes de substituir os antigos. Em qualquer falha, a sessão permanece intacta.
  - **IDs duplicados.** O cadastro pelo menu rejeita ID repetido. Duplicatas vindas de arquivo são preservadas, como no formato M10, e a música é escolhida pela posição (`#`) na biblioteca.
  - **Sem exclusão de músicas.** A exclusão é opcional na M11, e o player não tem operação para retirar referências da fila e do histórico. Excluir deixaria ponteiros pendentes.
  - **Persistência.** Fila, histórico e música atual não são salvos; após carregar, o player começa vazio.

- **Problema encontrado e solução:**
  1. A biblioteca precisava ser listada e consultada por posição, mas o callback de `lse_percorrer` recebe só a carga. **Solução:** contextos `static` temporários, como em `persistencia.c`, sem mudar a interface da LSE (não reentrante).
  2. IDs repetidos vindos de arquivo não permitem escolher uma música só pelo ID. **Solução:** selecionar e enfileirar pela posição na biblioteca.
  3. Com a entrada redirecionada de um arquivo, os comandos digitados não aparecem na saída. **Solução:** modo `--roteiro`, que ecoa cada linha lida.

- **Evidências de testes:**
  - **Antes:** a aplicação ainda não tinha menu.
  - **Depois:** `make test_m11` imprime `M11: integracao aprovada`; o teste próprio imprime `test_app_m11: OK`.
  - Teste próprio: limites de 79 e 80 caracteres, duração negativa, ID duplicado, posições inválidas, carga inválida preservando a sessão, entradas inválidas no menu, linha longa, CRLF, EOF e modo roteiro.
  - **Duas execuções:** a primeira cadastrou A, B e C e salvou; a segunda carregou as 3 músicas na mesma ordem, com o player vazio. No teste próprio, as duas execuções são duas chamadas de `miniplayer_executar` no mesmo processo (sessões independentes); a demonstração com dois processos é feita pelos roteiros de `docs/roteiro-m11/`.
  - **Arquivo inválido** (`1;A;B;xx`): carga recusada com a mensagem "Sessão preservada"; biblioteca, música atual e fila mantidas.
  - **Regressão:** `make test_missoes` passa de M03 a M11, e `make test` também.
  - **Memória:** `make test_m11_san` e `make test_app_san` (AddressSanitizer e UBSan) sem diagnósticos. Falhas de alocação não foram simuladas.

- **Próxima ação:**
  M12 (09/12): apresentação. Roteiros de `docs/roteiro-m11/` incluídos (`make roteiro_m11` roda as 4 execuções), binários de `build/` retirados do Git (com `.gitignore`) e README, arquitetura, contratos e relatório de testes atualizados até a M11. Falta ensaiar a demonstração.
