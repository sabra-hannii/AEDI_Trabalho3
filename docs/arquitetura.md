# Arquitetura
Estado atual: implementado até a M08. A integração no `miniplayer` (M09) ainda não foi feita.

## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música (`t_musica`): criar e destruir | biblioteca padrão |
| lse | Nós genéricos e encadeamento (com ponteiro `fim`); inserir (início, fim, ordenado), remover, buscar, percorrer e destruir | biblioteca padrão |
| pilha | Política LIFO (topo = início da lista) | lse |
| player | Navegação: música atual, histórico e avanço (duas pilhas) | pilha, musica (só o tipo) |
| fila | Política FIFO (frente = início da lista; enfileira no fim) | lse |
| miniplayer | Simulação e integração (M09, ainda não integra) | demais TADs |

## Diagrama de dependências
```
miniplayer ──► player ──► pilha ──┐
    │             └──► musica     ├──► lse ──► t_elem (interno a lse.c)
    └──────────► fila ────────────┘
```
`miniplayer → fila` e `miniplayer → player` são ligações previstas para a M09. A seta `player → musica` usa apenas o tipo `t_musica *`.

## Regras de encapsulamento
- `t_elem` é privado a `lse.c`, e `t_lse`, `t_pilha`, `t_player` e `t_fila` são tipos opacos.
- Pilha, player e fila usam só a interface pública do módulo abaixo deles. Não acessam nós nem campos e não duplicam encadeamento.

## Decisões técnicas
- **Por que `void *`?** A LSE não conhece `t_musica`: a mesma lista guarda `int`, músicas e serve de base para pilha e fila. As operações que dependem do tipo (comparar, visitar, destruir) são callbacks. O custo é perder a checagem de tipos em compilação (o chamador faz o cast) e a ambiguidade de `NULL`: `lse_primeiro`, `lse_buscar`, `pilha_topo` e similares devolvem `NULL` tanto para "vazio" ou "não encontrado" quanto para carga `NULL`. Por isso pilha e fila usam cargas não nulas.
- **Quem é dono das cargas?** A lista guarda o ponteiro, sem copiar, e libera só os **nós**. Remover devolve a carga ao chamador. `lse_destruir`, `pilha_destruir` e `fila_destruir` com callback `NULL` liberam só nós; com callback, liberam cada carga restante. As músicas pertencem à biblioteca (ou ao chamador, nos testes), e pilha, player e fila só as referenciam.
- **Como tratar referências compartilhadas?** A mesma `t_musica` pode estar ao mesmo tempo na biblioteca, no histórico, no avanço, como atual e na fila. Por isso o player destrói as pilhas com callback `NULL` e nunca libera músicas; só a biblioteca libera, com `musica_destruir`. Excluir uma música ainda referenciada deixa ponteiro pendente, e ainda não há proteção contra isso (exclusão segura é trabalho futuro).
- **Quando adicionar ponteiro `fim`?** Sem ele, `lse_inserir_fim` percorria a lista (O(n)), e a fila, que enfileira pelo fim, ficaria O(n) por operação. O `fim` foi adicionado na M08 só na `struct lse` privada, sem mudar nenhuma interface, e `lse_inserir_fim` passou a ser O(1). Invariantes: lista vazia ⇒ `inicio` e `fim` são `NULL`; um nó ⇒ `inicio == fim`; `fim->prox == NULL`. O `fim` é mantido em `lse_inserir_inicio` (lista vazia), `lse_inserir_fim`, `lse_remover_inicio` (ao esvaziar), `lse_remover` (se removeu o último; `NULL` se era o único) e `lse_inserir_ordenado` (inserção no final).