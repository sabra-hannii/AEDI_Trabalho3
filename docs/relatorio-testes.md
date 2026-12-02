# Relatório de testes

Todos os testes abaixo foram executados. O único que falhou (T16a) foi corrigido e passou no reteste (T16b). Os comandos usados estão na seção **Memória**.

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

## Casos-limite
- **Estrutura vazia:** coberta em T03 a T06 (`lse_criar`, `lse_tamanho`, `lse_primeiro`, `lse_destruir`), T12 (`lse_percorrer`), T24 (`lse_remover`), T25 (`lse_remover_inicio`), T30 (`lse_inserir_ordenado`), T40 (pilha vazia), T47 (`pilha_destruir` em pilha vazia) e T50 (player sem música). Uma lista esvaziada por remoções volta a se comportar como lista nova (T25, T27, T36).
- **Estrutura com um elemento:** coberta em T10 (`lse_inserir_inicio`), T23 e T25 (remoção do único elemento, que deixa a lista vazia e consistente), T27 (reinserção depois de esvaziar), T30 (primeiro elemento da inserção ordenada), T44 (reempilhar após esvaziar) e T51 (uma única música: o histórico continua vazio).
- **Chave inexistente:** coberta em T22 (`lse_buscar`) e em T24 e T26 (`lse_remover` devolve `NULL` e não altera a lista).
- **Chave duplicada / empates:** T26 confirma que `lse_buscar` e `lse_remover` atuam só na primeira ocorrência. T34 confirma que `lse_inserir_ordenado` preserva a ordem de chegada entre elementos de mesma chave.
- **Posição da inserção ordenada:** início (T31), fim (T32) e meio (T33), além de lista vazia (T30).
- **Mesma música (M07):** selecionar a referência que já é a atual não altera o estado nem o avanço (T54). A mesma música pode aparecer em posições diferentes do histórico.
- **Argumentos inválidos:** T17, T29, T35, T48, T57 e T58 cobrem lista, pilha ou controlador `NULL`, comparador `NULL` e música `NULL`. `lse_destruir(NULL, ...)`, `pilha_destruir(NULL, ...)` e `player_destruir(NULL)` são aceitos e não fazem nada, conforme os contratos.
- **Falha de alocação (estratégia de simulação):** não foi testada de forma automática. As opções avaliadas para simular são:
  - embrulhar o `malloc` com `-Wl,--wrap=malloc`, com uma variável de controle que faz a N-ésima chamada devolver `NULL`;
  - limitar a memória do processo com `ulimit -v`.

  O comportamento esperado, conforme os contratos, é: `lse_criar` devolver `NULL`; `lse_inserir_inicio`, `lse_inserir_fim` e `lse_inserir_ordenado` devolverem 0 sem alterar a lista. **Análise por inspeção do código (M05 a M07):**
  - `lse_inserir_ordenado` aloca o nó antes de qualquer religação, então a lista não muda se a alocação falhar.
  - `pilha_criar` libera o objeto pilha se `lse_criar` falhar.
  - `player_criar` libera o que já alocou se uma das pilhas falhar.
  - `player_reproduzir` empilha a atual no histórico antes de trocar a atual e de esvaziar o avanço; se o empilhamento falhar, retorna 0 com o estado intacto.
  - `player_anterior` e `player_avancar` consultam o topo, empilham no destino e só então desempilham da origem, preservando o estado em caso de falha.
- **Limitação conhecida (carga `NULL`):** `lse_primeiro` devolve `NULL` tanto para lista vazia quanto para um primeiro nó com carga `NULL` (ver "Carga `NULL`" nos contratos). Por isso os testes de `lse_buscar` e `lse_remover` não usam carga `NULL`, e só `lse_tamanho` diferencia os dois casos. Pela mesma razão, a pilha não aceita `NULL` como carga útil (ambíguo com pilha vazia), e o player não armazena `NULL` nas pilhas.
- **Referências pendentes (M07):** o player guarda referências emprestadas. Se a biblioteca excluir uma música ainda referenciada, a referência fica pendente. Não há teste nem proteção nesta missão; a exclusão segura fica para uma missão posterior.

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
```

**Atenção:** os enunciados das M05 a M07 mandam usar `make test_m05`, `make test_m07` e `make test_missoes`, mas o `Makefile` da raiz deste projeto não inclui os `Makefile.incremental`, então esses alvos devolvem `No rule to make target`. Por isso usamos sempre `make -f missoes/MXX/Makefile.incremental test_mXX`.

**Verificação de memória (exemplo, M04):**

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined \
    missoes/M04/test_m04.c src/lse.c -o build/m04 && ./build/m04
```

## Problemas encontrados e corrigidos

### M01
Nenhum problema registrado.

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