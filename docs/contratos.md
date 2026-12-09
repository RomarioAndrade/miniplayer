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

## M02 — Contratos da LSE (lista vazia)

### `t_lse *lse_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: em sucesso, lista com `inicio == NULL` e `tamanho == 0`.
- Retorno: ponteiro para a lista em sucesso; `NULL` se `malloc` falhar (nada fica alocado).
- Memória: a LSE aloca a estrutura `t_lse`; quem chama deve liberá-la com `lse_destruir`.
- Invariantes: estabelece todas as invariantes da LSE (lista vazia).
- Testes: `missoes/M02/TESTE_INCREMENTAL_M02.c` (`teste_lista_vazia`), `tests/test_lse.c`.

### `int lse_tamanho(const t_lse *lista)`
- Pré-condições: `lista` criada por `lse_criar` (ou `NULL`).
- Pós-condições: a lista não é alterada.
- Retorno: número de elementos; `0` para lista recém-criada; `0` se `lista == NULL` (decisão defensiva).
- Memória: não aloca nem libera.
- Invariantes: preservadas (função somente de consulta).
- Testes: `teste_lista_vazia`.

### `void *lse_primeiro(const t_lse *lista)`
- Pré-condições: `lista` criada por `lse_criar` (ou `NULL`).
- Pós-condições: a lista não é alterada; a carga não é removida.
- Retorno: carga do primeiro nó; `NULL` se a lista estiver vazia ou for `NULL`.
- Memória: não aloca nem libera; a carga continua pertencendo a quem a inseriu.
- Invariantes: preservadas (função somente de consulta).
- Testes: `teste_lista_vazia`.

### `void lse_destruir(t_lse *lista, void (*destruir_carga)(void *))`
- Pré-condições: `lista` criada por `lse_criar`; `destruir_carga` sabe destruir as cargas (ex.: `musica_destruir`).
- Pós-condições: cargas, nós e lista liberados.
- Retorno: nenhum.
- Memória: com `destruir_carga == NULL`, as cargas não são liberadas.
- Invariantes: não se aplica (a lista deixa de existir).
- Testes: `teste_lista_vazia` (lista vazia, `destruir_carga == NULL`), verificado sem vazamentos com `-fsanitize=address`.


## M03 — Contratos da LSE (inserção no início e percurso)

### `int lse_inserir_inicio(t_lse *lista, void *carga)`
- Pré-condições: `lista` criada por `lse_criar` (ou `NULL`); `carga` pode ser qualquer ponteiro, inclusive `NULL`.
- Pós-condições: em sucesso, o novo nó passa a ser o primeiro, seu `prox` aponta para o antigo primeiro e `tamanho` aumenta em 1. Em falha, a lista não é alterada.
- Retorno: `1` em sucesso; `0` se `lista == NULL` ou se o `malloc` do nó falhar.
- Memória: a LSE aloca o nó (`t_elem`). A carga não é copiada nem alocada pela lista, e continua pertencendo a quem a inseriu. O nó é liberado por `lse_destruir`; a carga só é liberada se for passada uma função `destruir_carga`.
- Decisão sobre carga `NULL`: é aceita. Um nó com carga `NULL` é um nó válido e conta no `tamanho`. Consequência: `lse_primeiro` devolve `NULL` tanto para lista vazia quanto para primeiro elemento com carga `NULL`; para distinguir, usar `lse_tamanho`.
- Invariantes preservadas: após a inserção, `inicio != NULL` e `tamanho > 0`; o último nó continua com `prox == NULL`; o número de nós alcançáveis a partir de `inicio` é igual a `tamanho`; não há ciclos.
- Testes: `missoes/M03/test_m03.c` (`teste_encadeamento_e_percurso`, `teste_carga_generica`, `teste_carga_nula`, `lse_inserir_inicio(NULL, NULL) == 0` no `main`).

### `void lse_percorrer(const t_lse *lista, t_lse_visitar cb_visitar)`
- Pré-condições: `lista` criada por `lse_criar` (ou `NULL`); `cb_visitar` é uma função `void f(void *carga)` (ou `NULL`).
- Pós-condições: a lista não é alterada; `cb_visitar` é chamado uma vez para cada nó, do início ao fim, recebendo a carga do nó.
- Retorno: nenhum. Lista vazia: o callback nunca é chamado. `lista == NULL` ou `cb_visitar == NULL`: não faz nada.
- Memória: não aloca nem libera. O callback não deve inserir nem remover nós durante o percurso.
- Invariantes: preservadas (função somente de leitura sobre a cadeia).
- Testes: `teste_lista_vazia`, `teste_encadeamento_e_percurso`, `teste_carga_generica`, `teste_carga_nula`.

## M04 — Contratos da LSE (inserção no fim, busca e remoção)

Nesta missão a LSE continua sem ponteiro `fim`. Por isso `lse_inserir_fim`, `lse_buscar` e `lse_remover` percorrem a cadeia e custam O(n); `lse_remover_inicio` custa O(1).

### `int lse_inserir_fim(t_lse *lista, void *carga)`
- Pré-condições: `lista` criada por `lse_criar` (ou `NULL`); `carga` pode ser qualquer ponteiro, inclusive `NULL` (decisão da M03).
- Pós-condições: em sucesso, um novo nó com a carga passa a ser o último, o antigo último aponta para ele, `tamanho` aumenta em 1 e a ordem dos demais elementos é preservada. Em lista vazia, o novo nó passa a ser também o primeiro. Em falha, a lista não é alterada.
- Retorno: `1` em sucesso; `0` se `lista == NULL` ou se o `malloc` do nó falhar.
- Memória: a LSE aloca o nó (`t_elem`) e confere o `malloc` antes de usá-lo. A carga não é copiada e continua pertencendo a quem a inseriu.
- Invariantes preservadas: o último nó tem `prox == NULL`; há exatamente `tamanho` nós alcançáveis a partir de `inicio`; `tamanho == 0` só se `inicio == NULL`; sem ciclos.
- Testes: `missoes/M04/test_m04.c` (`teste_inserir_fim_e_buscar`, `teste_remover_cabeca_meio_cauda`, `teste_remover_inicio`, `teste_generico_musicas`, `teste_argumentos_invalidos`, que confere `lse_inserir_fim(NULL, &x) == 0`).

### `void *lse_buscar(const t_lse *lista, const void *chave, t_comparador comparar)`
- Pré-condições: `lista` criada por `lse_criar` (ou `NULL`); `comparar(carga, chave)` devolve `0` quando a carga corresponde à chave e não altera a lista.
- Pós-condições: a lista não é alterada (nem a ordem, nem o `tamanho`).
- Retorno: a **primeira** carga, na ordem da lista, para a qual `comparar(carga, chave) == 0`; `NULL` se nenhuma corresponder, ou se `lista` ou `comparar` for `NULL`.
- Memória: não aloca nem libera. A carga devolvida continua pertencendo a quem a inseriu e continua na lista.
- Invariantes: preservadas (função somente de consulta).
- Testes: `teste_inserir_fim_e_buscar` (elemento presente no início, no meio e no fim; ausente), `teste_generico_musicas` (busca por `id` em registros de música), `teste_argumentos_invalidos` (lista `NULL` e lista vazia).

### `void *lse_remover(t_lse *lista, const void *chave, t_comparador comparar)`
- Pré-condições: `lista` criada por `lse_criar` (ou `NULL`); `comparar` é uma função válida (não `NULL`) com o mesmo significado de `lse_buscar`.
- Pós-condições: em sucesso, remove só a **primeira** ocorrência correspondente à chave e religa a cadeia (se era a cabeça, `inicio` passa a apontar para o próximo; senão, o nó anterior passa a apontar para o próximo), e `tamanho` diminui em 1. Se não houver correspondência, a lista não é alterada.
- Retorno: a carga removida; `NULL` se não encontrar, ou se `lista` ou `comparar` for `NULL`.
- Memória: a LSE libera **somente o nó** (`t_elem`). A carga não é liberada: ela é devolvida a quem chamou, que passa a ser o responsável por ela e deve liberá-la se tiver sido alocada no heap. Depois de removida, a carga não é mais alcançada por `lse_destruir`.
- Invariantes preservadas: com a lista vazia depois da remoção, `inicio == NULL` e `tamanho == 0`; o último nó continua com `prox == NULL`; há exatamente `tamanho` nós alcançáveis; sem ciclos.
- Testes: `teste_remover_cabeca_meio_cauda` (remoção do meio, do fim e do início), `teste_remover_inicio` (chave duplicada remove só a primeira ocorrência; chave ausente não altera a lista; esvaziar e reinserir), `teste_generico_musicas`, `teste_argumentos_invalidos` (lista `NULL`, lista vazia, `comparar == NULL`).

### `void *lse_remover_inicio(t_lse *lista)`
- Pré-condições: `lista` criada por `lse_criar` (ou `NULL`).
- Pós-condições: em sucesso, `inicio` passa a apontar para o segundo nó (ou `NULL`, se só havia um) e `tamanho` diminui em 1. Em lista vazia ou `NULL`, nada é alterado.
- Retorno: a carga do primeiro nó; `NULL` se a lista estiver vazia ou for `NULL`.
- Memória: a LSE libera somente o nó removido. A carga é devolvida a quem chamou, que passa a ser o responsável por ela.
- Invariantes preservadas: as mesmas de `lse_remover`.
- Testes: `teste_remover_inicio` (lista vazia, lista com elementos, esvaziar por completo), `teste_argumentos_invalidos` (`lse_remover_inicio(NULL) == NULL`).

### `int lse_tamanho(const t_lse *lista)`
- A decisão da M02 continua valendo: `0` quando `lista == NULL`. O código foi alinhado com este contrato na M04 (antes devolvia `-1`).

### Observações
- **Ambiguidade do `NULL`:** como a carga `NULL` é aceita (M03), um retorno `NULL` em `lse_buscar`, `lse_remover` e `lse_remover_inicio` pode significar "não achou / lista vazia" ou "achou uma carga `NULL`". Por isso os testes da M04 não usam carga `NULL`; quem precisar distinguir os casos pode conferir `lse_tamanho` antes. Uma API futura poderia devolver `int` (achou / não achou) e entregar a carga por um parâmetro de saída (`void **`).
- **Nome do tipo do comparador:** o enunciado da M04 chama o tipo de `t_comparador_lse`; o `lse.h` do projeto usa `t_comparador`. Mantivemos `t_comparador` e não alteramos o cabeçalho.
- **Responsabilidade pela carga:** a LSE nunca libera a carga de um nó removido por `lse_remover` ou `lse_remover_inicio`; ela só libera cargas em `lse_destruir`, quando recebe uma função `destruir_carga`.

## M05 — Contratos da LSE (inserção ordenada)

Nesta missão a LSE continua sem ponteiro `fim`. A inserção ordenada percorre a cadeia até achar a posição, então custa O(n) no tempo e O(1) no espaço extra (só os ponteiros `anterior`, `atual` e `novo`).

### `int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar)`
- Pré-condições: `lista != NULL` e `comparar != NULL`. A lista deve estar previamente ordenada pelo **mesmo critério** de `comparar`. A operação não corrige uma lista desordenada. `carga` pode ser qualquer ponteiro, inclusive `NULL` (decisão da M03).
- Comparador: nesta operação é chamado como `comparar(carga_existente, carga_nova)`; os dois argumentos apontam para **cargas** (na M04, `lse_buscar` e `lse_remover` comparam uma carga com uma **chave**). O resultado é negativo, zero ou positivo conforme a primeira carga seja menor, igual ou maior que a segunda.
- Pós-condições: em sucesso, um novo nó com a carga é ligado entre `anterior` e `atual`, na primeira posição em que `comparar(atual->carga, carga_nova) > 0`; `tamanho` aumenta exatamente 1 e a lista continua ordenada. Em lista vazia, o novo nó passa a ser o primeiro. Em falha, a lista não é alterada.
- Empates (estabilidade): o novo elemento entra **depois** dos elementos já existentes com a mesma chave, mantendo a ordem de chegada. Na prática, o laço avança enquanto `comparar(atual->carga, carga_nova) <= 0`.
- Retorno: `1` em sucesso; `0` se `lista == NULL`, se `comparar == NULL` ou se o `malloc` do nó falhar.
- Memória: a LSE aloca o nó (`t_elem`) e confere o `malloc` antes de qualquer alteração da lista. A carga não é copiada (nenhuma cópia de `t_musica` é feita) e continua pertencendo a quem a inseriu.
- Invariantes preservadas: `inicio` aponta para o primeiro nó, ou é `NULL` com a lista vazia; há exatamente `tamanho` nós alcançáveis a partir de `inicio`; `tamanho == 0` só se `inicio == NULL`; o último nó tem `prox == NULL`; sem ciclos; nenhum nó fica inacessível.
- Complexidade: tempo O(n) no pior caso (inserir no fim ou com todos os elementos menores), O(1) se o novo for o menor; espaço extra O(1).
- Testes: `missoes/M05/test_m05.c` (`teste_vazia_inicio_meio_fim`, `teste_duplicados_estaveis`, `teste_invalido_e_reinsercao`).

### Observações
- **Critério único por lista:** inserir com critérios diferentes na mesma lista (por exemplo, por `id` e depois por título) quebra a ordenação, porque a função só olha onde o novo elemento cabe segundo o critério recebido naquela chamada. A lista precisa ser sempre construída com o mesmo comparador.
- **Nome do tipo do comparador:** o enunciado da M05 chama o tipo de `t_lse_comparador`; o `lse.h` do projeto usa `t_comparador`. Mantivemos `t_comparador` e não alteramos o cabeçalho. A assinatura usada é a prevista no `include/lse.h` do kit inicial.
- **Ordem entre `lse_buscar` e `lse_remover`:** a lista ordenada não muda o funcionamento dessas funções; elas continuam percorrendo do início e agindo na primeira correspondência. Uma busca mais rápida em lista ordenada pode ser considerada em missão futura.

## M06 — Contratos da Pilha

A pilha é implementada por composição: `struct pilha { t_lse *lista; }` fica privada em `src/pilha.c`, e a pilha usa só a interface pública de `lse.h`.

### Invariante da Pilha
- Toda pilha devolvida por `pilha_criar` tem `lista != NULL`, e essa lista é usada só por ela.

### `t_pilha *pilha_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: em sucesso, pilha vazia com uma lista vazia própria (criada por `lse_criar`).
- Retorno: ponteiro para a pilha em sucesso; `NULL` se `lse_criar` ou o `malloc` da pilha falharem.
- Falha parcial: se a lista foi criada e o `malloc` da pilha falhou, a lista é liberada com `lse_destruir(lista, NULL)` antes de devolver `NULL`. Em qualquer falha, nada fica alocado.
- Memória: a pilha aloca o `t_pilha` e a LSE aloca a `t_lse`. Quem chama deve liberar as duas com `pilha_destruir`.
- Invariantes: estabelece a invariante da pilha e as invariantes da LSE (lista vazia).
- Complexidade: O(1).
- Delegação: `lse_criar`.

### `int pilha_empilhar(t_pilha *pilha, void *carga)`
- Pré-condições: `pilha` criada por `pilha_criar`, ou `NULL`; `carga` não nula (NULL seria ambíguo com o retorno de pilha vazia).
- Pós-condições: em sucesso, `carga` passa a ser o topo. Em falha, a pilha não muda.
- Retorno: `1` em sucesso; `0` com `pilha == NULL` ou falha de alocação do nó.
- Memória: a LSE aloca o nó; a carga não é copiada e continua pertencendo a quem a empilhou.
- Complexidade: O(1).
- Delegação: `lse_inserir_inicio`.
- Testes: T27, T28, T29.

### `void *pilha_desempilhar(t_pilha *pilha)`
- Pré-condições: `pilha` criada por `pilha_criar`, ou `NULL`.
- Pós-condições: o topo é removido e o elemento abaixo dele vira o novo topo.
- Retorno: a carga do topo, **sem liberá-la**; `NULL` com pilha vazia ou `pilha == NULL`.
- Memória: a LSE libera o nó; liberar a carga é responsabilidade de quem desempilha (se for o dono).
- Complexidade: O(1).
- Delegação: `lse_remover_inicio`.
- Testes: T27, T28, T29.

### `void *pilha_topo(const t_pilha *pilha)`
- Pré-condições: `pilha` criada por `pilha_criar`, ou `NULL`.
- Pós-condições: a pilha não é alterada; a carga do topo não é removida.
- Retorno: a carga do topo (a primeira da lista); `NULL` com pilha vazia ou `pilha == NULL`.
- Memória: não aloca nem libera; a carga continua pertencendo a quem a empilhou.
- Complexidade: O(1).
- Delegação: `lse_primeiro`.

### `void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *))`
- Pré-condições: `pilha` criada por `pilha_criar`, ou `NULL`. Se `destruir_carga != NULL`, cada carga armazenada deve ter propriedade exclusiva da pilha e saber ser destruída por essa função.
- Pós-condições: nós, lista e o objeto pilha são liberados. As cargas só são liberadas se `destruir_carga != NULL`.
- Retorno: nenhum.
- `pilha == NULL`: operação sem efeito.
- Memória: libera a lista com `lse_destruir(pilha->lista, destruir_carga)`, repassando o callback sem alterá-lo, e depois libera o `t_pilha` com `free`. A lista é destruída antes da pilha porque o ponteiro para ela está guardado dentro da pilha.
- Propriedade das cargas: com `destruir_carga == NULL`, as cargas não são tocadas. É o uso previsto para o histórico, em que as músicas pertencem à biblioteca.
- Invariantes: não se aplica (a pilha deixa de existir).
- Complexidade: O(n), com n cargas armazenadas, sem contar o custo do callback.
- Delegação: `lse_destruir`.

## M07 — Contratos do Player (histórico e navegação)

O `player` é implementado por composição: `struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; }` fica privada em `src/player.c`, e só a interface pública de `pilha.h` é usada. As músicas pertencem ao chamador (a biblioteca, nos testes) e o `player` só guarda referências.

### Invariantes do Player
- Todo `player` devolvido por `player_criar` tem `historico != NULL` e `avanco != NULL`, duas pilhas independentes usadas só por ele.
- `atual == NULL` se, e somente se, nenhuma música foi reproduzida; nesse caso as duas pilhas estão vazias.
- As pilhas nunca contêm `NULL`.
- O `player` nunca libera músicas.

### `t_player *player_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: em sucesso, controlador sem música atual e com duas pilhas vazias.
- Retorno: ponteiro para o `player`; `NULL` em falha.
- Falha parcial: se o `malloc` do `t_player` falhar, nada foi alocado. Se a criação do histórico falhar, o `t_player` é liberado. Se a do avanço falhar, o histórico é destruído e o `t_player` é liberado. Em qualquer falha, nada fica alocado.
- Memória: aloca o `t_player` e as duas pilhas. Quem chama deve liberar tudo com `player_destruir`.
- Complexidade: O(1).
- Testes: T30, T31.

### `int player_reproduzir(t_player *p, t_musica *m)`
- Pré-condições: `p` criado por `player_criar`, ou `NULL`; `m` apontando para uma música válida, ou `NULL`.
- Pós-condições: em sucesso, `m` passa a ser a música atual; se havia música atual diferente de `m`, ela foi empilhada no histórico; o avanço foi esvaziado. Se `m` é a mesma referência da atual, nada muda (inclusive o avanço é preservado). Em falha, o estado não muda.
- Retorno: `1` em sucesso; `0` se `p == NULL`, `m == NULL` ou se empilhar a música atual no histórico falhar.
- Comparação: a "mesma música" é a **mesma referência** (o mesmo endereço), não o mesmo `id`.
- Ordem: a música atual é empilhada **antes** de qualquer alteração; assim, se a alocação falhar, nem `atual` nem o avanço mudam. A primeira reprodução não empilha `NULL`.
- Memória: não copia nem libera músicas; o esvaziamento do avanço só libera nós das pilhas.
- Complexidade: O(k), com k o tamanho do avanço; O(1) sem ramificação.
- Testes: T30, T32.

### `int player_anterior(t_player *p)`
- Pré-condições: `p` criado por `player_criar`, ou `NULL`.
- Pós-condições: em sucesso, a música atual vai para o topo do avanço e o topo do histórico passa a ser a música atual. Se o histórico estiver vazio, nada muda.
- Retorno: `1` em sucesso; `0` com `p == NULL`, histórico vazio ou falha ao empilhar no avanço.
- Ordem: consulta o topo do histórico antes de remover, empilha a atual no avanço e só depois desempilha o histórico; em falha, o estado anterior fica intacto.
- Complexidade: O(1).
- Testes: T30, T33.

### `int player_avancar(t_player *p)`
- Pré-condições: `p` criado por `player_criar`, ou `NULL`.
- Pós-condições: operação simétrica de `player_anterior`: a música atual vai para o histórico e o topo do avanço passa a ser a atual. Se o avanço estiver vazio, nada muda.
- Retorno: `1` em sucesso; `0` com `p == NULL`, avanço vazio ou falha ao empilhar no histórico.
- Ordem e complexidade: as mesmas de `player_anterior` (O(1)).
- Testes: T30, T33.

### `t_musica *player_atual(const t_player *p)`
- Pré-condições: `p` criado por `player_criar`, ou `NULL`.
- Pós-condições: o controlador não é alterado.
- Retorno: a referência da música atual; `NULL` se nenhuma música foi reproduzida ou se `p == NULL`.
- Complexidade: O(1).
- Testes: T30.

### `void player_destruir(t_player *p)`
- Pré-condições: `p` criado por `player_criar`, ou `NULL`.
- Pós-condições: as duas pilhas e o controlador são liberados. As músicas **nunca** são liberadas.
- `p == NULL`: operação sem efeito.
- Memória: chama `pilha_destruir(..., NULL)` nas duas pilhas; o callback `NULL` deixa as cargas intactas, pois as músicas pertencem à biblioteca (ou ao chamador).
- Complexidade: O(h + k), com h e k os tamanhos do histórico e do avanço, sem tocar nas músicas.
- Testes: T30, T31.

### Observações
- **Referências pendentes:** o `player` não avisa se uma música for liberada por outro módulo. Enquanto a exclusão segura (remover a música das pilhas antes de liberá-la) não existir, o chamador não deve liberar músicas ainda referenciadas pelo controlador.
- **Sem `NULL` nas pilhas:** como `NULL` é ambíguo com o retorno de pilha vazia na M06, o `player` rejeita `m == NULL` e não empilha a música atual quando ela é `NULL`.
- **Falhas de alocação:** o kit não as simula; elas foram simuladas por `tests/test_player_falha.c`, com uma pilha falsa com falhas programáveis (T31 a T33). A falha do primeiro `malloc` (o do `t_player`) não é simulada.

## M08 — Contratos da Fila e atualização da LSE (`fim`)

A fila é implementada por composição: `struct fila { t_lse *lista; }` fica privada em `src/fila.c`, e a fila usa só a interface pública de `lse.h`. Na LSE, a `struct lse` (privada em `src/lse.c`) ganhou o campo `t_elem *fim`; `include/lse.h` e as assinaturas públicas não mudaram.

### Invariante da Fila
- Toda fila devolvida por `fila_criar` tem `lista != NULL`, e essa lista é usada só por ela. A frente da fila é o primeiro nó da lista e a ordem é a de chegada (FIFO): o que entra por último fica no fim da lista.

### `t_fila *fila_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: em sucesso, fila vazia com uma lista vazia própria (criada por `lse_criar`).
- Retorno: ponteiro para a fila em sucesso; `NULL` se o `malloc` da fila ou `lse_criar` falharem.
- Falha parcial: o `malloc` da fila é feito primeiro; se `lse_criar` falhar, a fila já alocada é liberada com `free` antes de devolver `NULL`. Em qualquer falha, nada fica alocado.
- Memória: a fila aloca o `t_fila` e a LSE aloca a `t_lse`. Quem chama deve liberar as duas com `fila_destruir`.
- Invariantes: estabelece a invariante da fila e as invariantes da LSE (lista vazia: `inicio == NULL`, `fim == NULL`, `tamanho == 0`).
- Complexidade: O(1).
- Delegação: `lse_criar`.
- Testes: T34.

### `int fila_enfileirar(t_fila *f, void *c)`
- Pré-condições: `f` criada por `fila_criar`, ou `NULL`; carga não nula é o uso previsto (NULL seria ambíguo com o retorno de fila vazia).
- Pós-condições: em sucesso, `c` passa a ser a última da fila; a frente não muda (se a fila estava vazia, `c` é a frente). Em falha, a fila não muda.
- Retorno: `1` em sucesso; `0` com `f == NULL` ou falha de alocação do nó.
- Memória: a LSE aloca o nó; a carga não é copiada e continua pertencendo a quem a enfileirou.
- Complexidade: O(1) (antes da otimização da LSE era O(n); ver a arquitetura da M08).
- Delegação: `lse_inserir_fim`.
- Testes: T34, T36, T37.

### `void *fila_desenfileirar(t_fila *f)`
- Pré-condições: `f` criada por `fila_criar`, ou `NULL`.
- Pós-condições: a frente é removida e o elemento seguinte vira a nova frente; se era o único, a fila fica vazia.
- Retorno: a carga da frente, **sem liberá-la**; `NULL` com fila vazia ou `f == NULL`.
- Memória: a LSE libera o nó; liberar a carga é responsabilidade de quem desenfileira (se for o dono).
- Complexidade: O(1).
- Delegação: `lse_remover_inicio`.
- Testes: T34, T35.

### `void *fila_frente(const t_fila *f)`
- Pré-condições: `f` criada por `fila_criar`, ou `NULL`.
- Pós-condições: a fila não é alterada; a carga da frente não é removida.
- Retorno: a carga da frente (a primeira da lista); `NULL` com fila vazia ou `f == NULL`.
- Memória: não aloca nem libera; a carga continua pertencendo a quem a enfileirou.
- Complexidade: O(1).
- Delegação: `lse_primeiro`.
- Testes: T34.

### `void fila_destruir(t_fila *f, void (*d)(void *))`
- Pré-condições: `f` criada por `fila_criar`, ou `NULL`. Se `d != NULL`, cada carga que ainda estiver na fila deve ter propriedade exclusiva da fila e saber ser destruída por essa função.
- Pós-condições: nós, lista e o objeto fila são liberados. As cargas só são liberadas se `d != NULL`.
- Retorno: nenhum.
- `f == NULL`: operação sem efeito.
- Memória: libera a lista com `lse_destruir(f->lista, d)`, repassando o callback sem alterá-lo, e depois libera o `t_fila` com `free`. A lista é destruída antes da fila porque o ponteiro para ela está guardado dentro da fila.
- Propriedade das cargas: com `d == NULL`, as cargas não são tocadas; cargas já desenfileiradas não são afetadas, pois já saíram da fila.
- Invariantes: não se aplica (a fila deixa de existir).
- Complexidade: O(n), com n cargas restantes na fila, sem contar o custo do callback.
- Delegação: `lse_destruir`.
- Testes: T35, T39.

### Atualização do contrato da LSE (ponteiro `fim`)
- Interface: `include/lse.h` e as assinaturas públicas não mudaram; o `fim` é detalhe interno de `src/lse.c`, então pilha, player e testes anteriores seguem sem alteração (T38).
- Invariantes acrescentadas: lista vazia tem `inicio == NULL`, `fim == NULL` e `tamanho == 0`; lista não vazia tem `fim` alcançável a partir de `inicio` e `fim->prox == NULL`; com um nó, `inicio == fim`; o número de nós alcançáveis é `tamanho`.
- `lse_inserir_fim`: pré-condições, pós-condições e retorno **inalterados** (`1` em sucesso; `0` com lista `NULL` ou falha de `malloc`, sem alterar a lista). Complexidade: de O(n) para **O(1)**, pois liga direto em `fim` sem percorrer. Testes: T36, T37.
- `lse_inserir_inicio`, `lse_inserir_ordenado`, `lse_remover_inicio` e `lse_remover`: contratos de retorno **inalterados**; passam a manter o `fim` (lista vazia, inserção ou remoção do último nó) e as complexidades continuam as mesmas (O(1), O(n), O(1) e O(n)). Testes: T36, T38.
- `lse_criar` passa a iniciar `fim = NULL`; `lse_destruir`, `lse_buscar`, `lse_percorrer`, `lse_primeiro` e `lse_tamanho` não alteram o `fim`.

### Observações
- A API da fila não tem `fila_vazia` nem `fila_tamanho`: uma fila vazia é reconhecida por `fila_frente(f) == NULL`, o que só é confiável com cargas não nulas (o mesmo cuidado da pilha).
- A fila e a lista são donas apenas dos nós; as cargas pertencem a quem as enfileirou, exceto quando `fila_destruir` recebe um callback.
- A integração da fila com o player fica para a M09.

## M09 — Contratos da fila de reprodução no Player

O `player` da M07 ganhou uma terceira estrutura privada, `t_fila *reproducao`, com as músicas a tocar em seguida. `include/player.h` continua expondo só `typedef struct player t_player`, e `src/player.c` usa apenas as interfaces públicas de `pilha.h` e `fila.h`. As músicas pertencem à biblioteca: o player guarda só referências, e a aplicação deve mantê-las válidas enquanto estiverem no player.

### Invariantes do Player (acréscimo da M09)
- As pilhas (histórico e avanço) e a fila nunca guardam `NULL`.
- A ordem da fila é a ordem de `player_enfileirar`; só `player_proximo` retira entradas, uma por vez.
- `player_reproduzir`, `player_anterior` e `player_avancar` não alteram a fila.
- A mesma música pode estar ao mesmo tempo como atual, nas pilhas e na fila, e mais de uma vez na fila.

### `int player_enfileirar(t_player *p, t_musica *m)`
- Pré-condições: `p` criado por `player_criar`, ou `NULL`; `m` é uma referência não nula a uma música da biblioteca.
- Pós-condições: em sucesso, `m` passa a ser a última da fila; a música atual e as pilhas não mudam. Em falha, nada muda. Duplicatas são permitidas.
- Retorno: `1` em sucesso; `0` com `p == NULL`, `m == NULL` ou falha de alocação do nó.
- Memória: a fila aloca o nó; a música não é copiada e continua pertencendo à biblioteca.
- Complexidade: O(1), porque a LSE mantém o ponteiro `fim` (M08).
- Delegação: `fila_enfileirar`.
- Testes: T40, T44, T46.

### `t_musica *player_proxima(const t_player *p)`
- Pré-condições: `p` criado por `player_criar`, ou `NULL`.
- Pós-condições: o player não é alterado; a música da frente não é retirada.
- Retorno: a música da frente da fila; `NULL` com fila vazia ou `p == NULL`.
- Memória: não aloca nem libera; a música continua pertencendo à biblioteca.
- Complexidade: O(1).
- Delegação: `fila_frente`.
- Testes: T40, T41, T46.

### `int player_proximo(t_player *p)`
- Pré-condições: `p` criado por `player_criar`, ou `NULL`.
- Pós-condições: em sucesso, a música da frente é reproduzida e **exatamente uma** entrada sai da fila. A reprodução segue o contrato de `player_reproduzir` (M07): se a música já for a atual, apenas consome a entrada, sem mudar histórico nem avanço; se for diferente, a atual vai para o histórico (a primeira reprodução não empilha `NULL`) e o avanço é esvaziado.
- Retorno: `1` em sucesso; `0` com `p == NULL` ou fila vazia, sem alterar nada.
- Falha na reprodução: se `player_reproduzir` falhar (alocação ao empilhar no histórico), devolve `0` e preserva a fila, a música atual e as pilhas.
- Ordem das operações: consulta a frente com `fila_frente`, reproduz com `player_reproduzir` (única etapa que pode falhar) e só então retira a entrada com `fila_desenfileirar`, que não aloca. Assim uma falha nunca faz uma música sair da fila sem ser tocada.
- Memória: a LSE libera o nó retirado; a música não é liberada.
- Complexidade: O(k + 1), com k entradas do avanço a esvaziar quando a música muda.
- Delegação: `fila_frente`, `player_reproduzir` e `fila_desenfileirar`.
- Testes: T45, T46.

### Atualização dos contratos da M07
- `player_criar`: passa a criar também a fila vazia. Em qualquer falha, libera só o que já tinha dado certo (as duas pilhas e o `t_player`, conforme o ponto da falha) e devolve `NULL`. Complexidade O(1). Testes: T43.
- `player_destruir`: passa a destruir também a fila, sempre com destruidor `NULL` nas três estruturas; as músicas nunca são liberadas. Complexidade O(h + a + q), com h histórico, a avanço e q fila. Testes: T42.
- `player_reproduzir`, `player_anterior`, `player_avancar` e `player_atual`: contratos **inalterados**. Nenhuma das três primeiras consome a fila; avançar no histórico não é o mesmo que consumir a fila. Testes: T41.

### Observações
- A API do player não tem exclusão de músicas da biblioteca: quem excluir uma música ainda referenciada pelo player deixa uma referência pendente. A exclusão segura continua fora do escopo.
- Os testes do kit não simulam falha de alocação; a ordem das operações em `player_proximo` e os casos de falha são verificados em `tests/test_player_falha.c`, com pilha e fila falsas.
- A persistência em arquivos é a próxima missão.

## M10 — Contratos da persistência da biblioteca

O módulo `persistencia` (`include/persistencia.h`, `src/persistencia.c`) grava a biblioteca em arquivo texto e a reconstrói em outra execução. O formato é uma música por linha, `id;título;artista;duração` (detalhes em `docs/arquitetura.md`, M10). A fila, o histórico e a música atual do player não são persistidos.

### `int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)`
- Pré-condições: `biblioteca` é uma lista válida cujas cargas são `t_musica` não nulas; `caminho` é uma string C não vazia.
- Pós-condições: em sucesso, o arquivo contém uma linha por música, na ordem da lista, com LF no fim de cada linha; lista vazia gera arquivo de zero bytes; o conteúdo anterior do arquivo é substituído. A lista e as músicas **não são modificadas**.
- Retorno: `1` se todas as escritas e o `fclose` tiverem sucesso; `0` com `biblioteca == NULL`, `caminho == NULL`, caminho vazio, registro inválido (carga `NULL`, duração negativa, título ou artista vazio, com mais de 79 bytes, sem `'\0'` no vetor ou contendo `;`, CR ou LF), falha ao abrir o arquivo ou erro de escrita ou de fechamento.
- Registro inválido: todos os registros são validados **antes** de abrir o arquivo com `"w"`; por isso, nesse caso a função devolve `0` sem tocar no arquivo existente.
- Erro de E/S: um erro durante a gravação ou no `fclose` devolve `0` e pode deixar o arquivo parcial (a substituição atômica é uma extensão opcional, não implementada).
- Memória: não aloca; o `FILE *` aberto é sempre fechado. O contexto do percurso (arquivo e indicador de erro) é privado e estático: a função é sequencial, não reentrante e não thread-safe.
- Complexidade: O(n) no tempo (dois percursos), com n músicas de tamanho limitado; O(1) de memória auxiliar.
- Delegação: `lse_percorrer` (validação e gravação).
- Testes: T49, T50, T51, T54, T56.

### `t_lse *biblioteca_carregar(const char *caminho)`
- Pré-condições: `caminho` é uma string C não vazia.
- Pós-condições: em sucesso, devolve uma **nova** lista com as músicas na ordem do arquivo, incluindo duplicatas; arquivo de zero bytes devolve lista vazia. Nenhuma outra biblioteca é alterada. Em erro, o arquivo é fechado e a lista parcial é destruída, com todas as músicas já criadas (`musica_destruir`).
- Retorno: a nova lista, ou `NULL` com `caminho == NULL`, caminho vazio, arquivo inexistente ou ilegível, linha inválida, erro de leitura (`ferror`), falha de alocação ou falha em `fclose`. Linha inválida significa: linha vazia; campos ausentes ou extras; id ou duração que não seja inteiro decimal (sinal opcional, dígitos, sem espaços), com texto sobrando ou fora do intervalo de `int`; duração negativa; título ou artista vazio ou com mais de 79 bytes; CR no meio de um campo; NUL embutido; linha com 256 bytes ou mais (sem contar o LF).
- Formatos aceitos: LF e CRLF como fim de linha, e a última linha sem quebra.
- Propriedade: o chamador passa a ser dono da lista e das músicas, e deve destruí-la com `lse_destruir(lista, musica_destruir)`. A aplicação carrega a nova biblioteca **antes** de substituir a antiga.
- Memória: usa um buffer local de 256 bytes; aloca as músicas com `musica_criar` e os nós com `lse_inserir_fim`. Se a inserção falhar, destrói a música ainda não inserida.
- Complexidade: O(n) no tempo, com n músicas de tamanho limitado (a inserção no fim é O(1), M08); O(1) de memória auxiliar além da lista carregada.
- Delegação: `lse_criar`, `lse_inserir_fim`, `musica_criar`, `musica_destruir` e `lse_destruir`.
- Testes: T52, T53, T54, T56.

### Observações
- Os contratos anteriores (LSE, pilha, fila e player) **não mudaram** nesta missão. O player não conhece a persistência: quem troca a biblioteca é a aplicação, e a ordem é carregar a nova, preparar um player vazio, destruir o player antigo e só então destruir a biblioteca antiga.
- Não há escape no formato: título ou artista com `;`, CR ou LF **não podem ser salvos** (`biblioteca_salvar` devolve `0`). Os limites contam bytes, não caracteres.
- Não há exigência de unicidade de IDs: duplicatas são salvas e carregadas como estão.
- Os testes do kit (`missoes/M10/test_m10.c`) não injetam falhas de alocação nem de escrita tardia. A validação prévia, a limpeza em erro e os casos de borda são verificados em `tests/test_salvar.c` e `tests/test_carregar.c`.

## M11 — Contratos da aplicação de terminal (`miniplayer`)

O módulo `miniplayer` (`include/miniplayer.h`, `src/miniplayer.c`) integra a biblioteca (LSE), o player e a persistência numa aplicação de terminal. Nenhum TAD novo foi criado: a sessão guarda uma `t_lse *biblioteca`, que **possui** as músicas, e um `t_player *player`, que só as referencia. Os comandos são digitados na entrada padrão, um por linha, e a reprodução é simulada. A API pública é opaca (`typedef struct miniplayer t_miniplayer`).

### Resultado de um comando
`enum { MP_ERRO = 0, MP_OK = 1, MP_SAIR = 2 }`. Todo comando devolve um desses valores. `MP_ERRO` significa que a mensagem de erro já foi impressa e que a sessão ficou **intacta**; só `MP_SAIR` encerra o laço do terminal.

### Invariantes da sessão
- A biblioteca é a dona das músicas; o player (música atual, histórico, avanço e fila) só guarda referências a músicas que estão na biblioteca.
- Nenhum comando remove música da biblioteca, então uma referência do player nunca fica pendente. A única operação que descarta músicas é o `carregar`, que também descarta o player antigo (ver abaixo).
- Um comando que falha (`MP_ERRO`) não altera a biblioteca, o player nem os arquivos existentes.

### `t_miniplayer *miniplayer_criar(void)`
- Pós-condições: sessão com biblioteca vazia e player vazio.
- Retorno: a sessão, ou `NULL` se alguma alocação falhar; nesse caso libera o que já tinha criado.
- Testes: T57 a T66 (cada teste cria uma sessão nova).

### `void miniplayer_destruir(t_miniplayer *app)`
- Pós-condições: destrói o **player antes da biblioteca** (o player só tem referências, e a biblioteca libera as músicas com `musica_destruir`) e depois a própria sessão. Aceita `NULL`.
- Testes: T57 a T66 e T73 (sem erros de memória nem vazamentos sob ASan).

### `int miniplayer_comando(t_miniplayer *app, const char *linha)`
- Pré-condições: `app` criado por `miniplayer_criar`; `linha` é uma string C sem o fim de linha.
- Pós-condições: remove os espaços do início, separa o primeiro token (o nome do comando) do resto (os argumentos) e executa o comando da tabela. Linha vazia ou só com espaços é ignorada. O nome do comando diferencia maiúsculas de minúsculas.
- Retorno: o valor do comando; `MP_OK` para linha vazia; `MP_ERRO` com `app == NULL`, `linha == NULL` ou comando desconhecido (`erro: comando desconhecido '...'. Digite 'ajuda'.`).
- Testes: T66, T70.

### `void miniplayer_executar(t_miniplayer *app)`
- Pós-condições: repete "mostra `miniplayer> `, lê uma linha, executa" até `MP_SAIR` ou até o fim da entrada (que age como `sair`). A linha lida aceita no máximo 254 caracteres; uma linha maior é rejeitada com mensagem e o resto dela é descartado. O CR antes do LF é ignorado, então arquivos CRLF funcionam como roteiro.
- Testes: T67 a T70 (roteiros lidos pela entrada padrão).

### Regras de leitura dos argumentos
- **Inteiros** (`ler_inteiro`): sinal opcional e dígitos decimais, sem espaços, consumindo o texto inteiro e dentro do intervalo de `int`. Rejeita `x`, `1.5`, `0x10` e `99999999999`.
- **Id repetido:** o `cadastrar` **recusa** um id que já existe. Ids repetidos só chegam por um arquivo carregado (a M10 permite duplicatas). Nesse caso o `localizar` mostra **todas** as ocorrências com a posição e avisa que o id se repete, e **todos os comandos por id usam a primeira ocorrência** (`buscar_por_id`, que usa `lse_buscar`). É assim que se distinguem ids duplicados.
- **Texto** (título e artista): de 1 a 79 bytes, sem quebra de linha; o `;` é o separador do `cadastrar`. Texto maior é **rejeitado** com mensagem, nunca cortado.

### Comandos da biblioteca
| Comando | Retorno e efeito | Erros (todos `MP_ERRO`, sessão intacta) | Complexidade | Testes |
|---|---|---|---|---|
| `cadastrar id;título;artista;duração` | `MP_OK`: valida **tudo antes** de `musica_criar` e insere no fim da biblioteca; mostra a música e o total. Espaços ao redor dos campos são removidos | sem argumentos (`uso`); campos faltando ou sobrando; id inválido; título ou artista vazio, com mais de 79 bytes ou com quebra de linha; duração inválida ou negativa; id já existente; falha de alocação (a música ainda não inserida é destruída) | O(n) (busca do id) mais O(1) da inserção no fim | T57 a T60 |
| `listar` | `MP_OK`: mostra a biblioteca na ordem, com a posição de cada música (ou `Biblioteca vazia`). Não altera nada | argumentos sobrando (`uso: listar`) | O(n) | T57 |
| `localizar <id>` | `MP_OK`: mostra todas as músicas com o id, com a posição, e avisa quando o id aparece mais de uma vez | sem argumento; id inválido; nenhuma música com o id | O(n) | T61, T62 |

### Comandos do player
Todos usam as funções do player (M07 e M09) sem alterar seus contratos.
| Comando | Retorno e efeito | Erros (todos `MP_ERRO`, sessão intacta) | Complexidade | Testes |
|---|---|---|---|---|
| `selecionar <id>` | `MP_OK`: toca a **primeira** música com o id (`player_reproduzir`); a anterior vai para o histórico e o avanço é esvaziado. Selecionar a música que já toca não muda nada (contrato da M07) | sem argumento; id inválido; id inexistente; falha de alocação | O(n) mais O(k) do avanço | T61, T64, T67 |
| `atual` | `MP_OK`: mostra a música tocando | argumentos sobrando; nenhuma música em reprodução | O(1) | T64, T67 |
| `enfileirar <id>` | `MP_OK`: coloca a primeira música com o id no fim da fila; a mesma música pode entrar mais de uma vez | sem argumento; id inválido ou inexistente; falha de alocação | O(n) mais O(1) | T64, T67 |
| `proximo` | `MP_OK`: retira a frente da fila e a toca (`player_proximo`); a atual vai para o histórico | argumentos sobrando; fila vazia; falha de alocação (a fila e a atual não mudam) | O(k + 1) | T64, T67 |
| `proxima` | `MP_OK`: só mostra a frente da fila, sem retirá-la | argumentos sobrando; fila vazia | O(1) | T64, T67 |
| `anterior` | `MP_OK`: volta para a última música do histórico; a atual vai para o avanço | argumentos sobrando; histórico vazio ou falha de alocação (o histórico é privado do player, então os dois casos não se distinguem; nada muda) | O(1) | T64, T67 |
| `avancar` | `MP_OK`: desfaz um `anterior`; selecionar ou consumir a fila apaga o avanço | argumentos sobrando; nada para avançar | O(1) | T64, T67 |

### Comandos de arquivo
O caminho é o argumento (sem espaços nas pontas, e pode conter espaços no meio) ou, se vazio, `data/biblioteca.txt`. Um caminho com 256 bytes ou mais é rejeitado. O formato é o da M10 (uma música por linha, `id;título;artista;duração`). Fila, histórico e música atual **não são salvos**.
| Comando | Retorno e efeito | Erros (todos `MP_ERRO`, sessão intacta) | Complexidade | Testes |
|---|---|---|---|---|
| `salvar [arquivo]` | `MP_OK`: grava a biblioteca com `biblioteca_salvar` (valida tudo antes de abrir o arquivo) e mostra quantas músicas salvou | caminho longo demais; `biblioteca_salvar` devolveu `0` (por exemplo, pasta inexistente); o arquivo antigo é preservado se houver registro inválido | O(n) | T64, T67, T69 |
| `carregar [arquivo]` | `MP_OK`: troca a biblioteca pela do arquivo e recomeça com um player **novo e vazio** (reprodução, fila e histórico zerados) | caminho longo demais; arquivo ausente, inválido ou sem memória (`A sessão atual não mudou`); falha ao criar o player novo | O(n) | T61, T65, T67 a T69 |

**Ordem do `carregar`** (preserva a sessão em qualquer falha): 1) `biblioteca_carregar` cria a biblioteca nova; 2) `player_criar` cria o player novo (se falhar, destrói a biblioteca nova); 3) destrói o **player antigo**; 4) destrói a **biblioteca antiga**; 5) adota a biblioteca e o player novos. Nada da sessão antiga é tocado antes de os dois objetos novos estarem prontos.

### Comandos gerais
| Comando | Retorno e efeito | Erros | Testes |
|---|---|---|---|
| `ajuda` | `MP_OK`: lista os comandos da tabela, com a sintaxe e a descrição | argumentos sobrando (`uso: ajuda`) | T66, T70 |
| `sair` | `MP_SAIR`: mostra `Encerrando.` | argumentos sobrando (`uso: sair`, `MP_ERRO`; o programa **não** encerra) | T66, T70 |

### Observações
- Os contratos anteriores (música, LSE, pilha, fila, player e persistência) **não mudaram** nesta missão; a aplicação só os usa.
- **Exclusão:** a aplicação **não oferece** comando de exclusão (o enunciado a torna opcional). Assim nenhuma música referenciada pelo player pode ser liberada. `remover`, `excluir`, `apagar` e `deletar` dão `comando desconhecido` (T63). Se um dia houver exclusão, ela terá de remover antes as referências do histórico, do avanço, da fila e da música atual.
- **Limite do `musica_criar`:** ele copia os textos com `strcpy` e não valida o tamanho. A aplicação protege a chamada validando antes o limite de 79 bytes (T58); o contrato da função em si não foi alterado.
- Os caminhos de falha de alocação dos comandos (`memória insuficiente`) existem no código, mas não são exercitados por teste, porque não há como forçar o `malloc` a falhar no aplicativo (ver o relatório de testes, M11).