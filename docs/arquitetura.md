# Arquitetura

## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música (`t_musica`): criar e destruir | biblioteca padrão |
| lse | Nós genéricos e encadeamento (com ponteiro `fim`); inserir (início, fim, ordenado), remover, buscar, percorrer e destruir | biblioteca padrão |
| pilha | Política LIFO (topo = início da lista) | lse |
| fila | Política FIFO (frente = início da lista; enfileira no fim) | lse |
| player | Navegação (música atual, histórico e avanço em duas pilhas) e fila de reprodução | pilha, fila, musica (só o tipo) |
| persistencia | Salvar e carregar a biblioteca em arquivo texto (`id;titulo;artista;duracao`) | lse, musica |
| miniplayer | Sessão (biblioteca + player), menu textual e carregamento seguro | player, persistencia, lse, musica |
| main | Ponto de entrada; opção `--roteiro` para demonstrações por arquivo de comandos | miniplayer |

## Diagrama de dependências
```
main ──► miniplayer ──► player ──► pilha ──┐
              │            ├─────► fila ───┼──► lse ──► t_elem (interno a lse.c)
              │            └─────► musica  │
              ├──► persistencia ───────────┘
              └──► musica
```
A seta `player → musica` usa apenas o tipo `t_musica *`. O arquivo `biblioteca.txt` é lido e gravado só por `persistencia`.

## Quem é dono de quê
| Objeto | Dono | Quem só referencia |
|---|---|---|
| `t_musica` | biblioteca (LSE da sessão) | atual, histórico, avanço e fila do player |
| nós de pilhas e fila | cada pilha e a fila | ninguém (`t_elem` é privado) |
| `t_player` e `t_lse` da biblioteca | sessão | ninguém |

Ordem de destruição: **player primeiro, biblioteca depois**, porque o player guarda referências para músicas da biblioteca.

## Fluxo de dados
- **Salvar:** a sessão entrega a biblioteca a `biblioteca_salvar`, que valida todos os registros antes de abrir o arquivo. Fila, histórico e música atual não são gravados.
- **Carregar:** `biblioteca_carregar` monta uma biblioteca nova, a sessão cria um player novo e vazio e só então troca e destrói os antigos. Qualquer falha deixa a sessão como estava.

## Regras de encapsulamento
- `t_elem` é privado a `lse.c`, e `t_lse`, `t_pilha`, `t_player`, `t_fila` e `t_sessao` são tipos opacos.
- Pilha, fila, player e persistência usam só a interface pública do módulo abaixo deles. Não acessam nós nem campos e não duplicam encadeamento.
- A sessão não é um TAD novo de dados: só agrupa biblioteca e player para que a troca dos dois seja feita de uma vez.

## Decisões técnicas
- **Por que `void *`?** A LSE não conhece `t_musica`: a mesma lista guarda `int`, músicas e serve de base para pilha e fila. As operações que dependem do tipo (comparar, visitar, destruir) são callbacks. O custo é perder a checagem de tipos em compilação (o chamador faz o cast) e a ambiguidade de `NULL`: `lse_primeiro`, `lse_buscar`, `pilha_topo` e similares devolvem `NULL` tanto para "vazio" ou "não encontrado" quanto para carga `NULL`. Por isso pilha e fila usam cargas não nulas.
- **Quem é dono das cargas?** A lista guarda o ponteiro, sem copiar, e libera só os **nós**. Remover devolve a carga ao chamador. `lse_destruir`, `pilha_destruir` e `fila_destruir` com callback `NULL` liberam só nós; com callback, liberam cada carga restante. As músicas pertencem à biblioteca (ou ao chamador, nos testes), e pilha, player e fila só as referenciam.
- **Como tratar referências compartilhadas?** A mesma `t_musica` pode estar ao mesmo tempo na biblioteca, no histórico, no avanço, como atual e na fila. Por isso o player destrói as pilhas e a fila com callback `NULL` e nunca libera músicas; só a biblioteca libera, com `musica_destruir`. Excluir uma música ainda referenciada deixaria ponteiro pendente; por isso a aplicação não oferece exclusão (ver abaixo).
- **Quando adicionar ponteiro `fim`?** Sem ele, `lse_inserir_fim` percorria a lista (O(n)), e a fila, que enfileira pelo fim, ficaria O(n) por operação. O `fim` foi adicionado na M08 só na `struct lse` privada, sem mudar nenhuma interface, e `lse_inserir_fim` passou a ser O(1). Invariantes: lista vazia ⇒ `inicio` e `fim` são `NULL`; um nó ⇒ `inicio == fim`; `fim->prox == NULL`. O `fim` é mantido em `lse_inserir_inicio` (lista vazia), `lse_inserir_fim`, `lse_remover_inicio` (ao esvaziar), `lse_remover` (se removeu o último; `NULL` se era o único) e `lse_inserir_ordenado` (inserção no final).

- **Como o player reúne navegação e fila?** O `t_player` ganhou um quarto campo, a `t_fila`, na M09. `player_proximo` consulta a frente, reproduz e só então retira da fila, de modo que uma falha não perde a entrada. Enfileirar não mexe na música atual nem nas pilhas, e a mesma referência pode entrar na fila mais de uma vez.
- **Por que uma sessão (M11)?** Carregar um arquivo troca biblioteca e player ao mesmo tempo. Agrupar os dois em `t_sessao` permite preparar tudo o que é novo antes de tocar no que existe e testar essa troca.
- **Carregamento seguro.** A nova biblioteca e o novo player são criados antes da substituição. Só depois o player antigo é destruído, depois a biblioteca antiga. Em falha, nada é alterado.
- **IDs duplicados.** O cadastro pelo menu recusa ID repetido, mas o formato do arquivo (M10) preserva duplicatas e a ordem. Por isso a aplicação escolhe e enfileira músicas pela **posição (`#`)** na biblioteca, e a busca por ID mostra todas as ocorrências.
- **Exclusão de músicas.** A aplicação não oferece exclusão. O player não tem operação para retirar referências da fila e do histórico, então excluir deixaria ponteiros pendentes. A biblioteca só cresce durante a sessão e só é liberada junto com ela.
- **O que é persistido.** Apenas a biblioteca. Fila, histórico e música atual valem só durante a execução, e após carregar o player começa vazio.
- **Contextos `static` temporários.** O callback de `lse_percorrer` recebe só a carga, então `persistencia.c` e `miniplayer.c` usam variáveis `static` para passar contexto durante um percurso. Isso mantém a interface da LSE intacta, ao custo de não ser reentrante nem seguro entre threads.