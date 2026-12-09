# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| miniplayer | Simulação e integração | demais TADs |

## Diagrama de dependências
MiniPlayer → (LSE, Pilha, Fila) → LSE → t_elem interno.

## Decisões técnicas
- **Por que `void *`?** Assim a mesma LSE guarda qualquer tipo (músicas, inteiros nos testes) sem conhecer `t_musica`. Comparar e destruir cargas fica a cargo de callbacks.
- **Quem é dono das cargas?** Quem as criou. A lista é dona só dos nós: remover devolve a carga sem liberá-la, e `lse_destruir` só libera as cargas se receber uma função destruidora.
- **Como tratar referências compartilhadas?** A biblioteca é dona das músicas; fila e histórico só guardam ponteiros para elas e são destruídos com `NULL`. Antes de liberar uma música, tirar as referências a ela da fila e do histórico.
- **Quando adicionar ponteiro `fim`?** Quando inserir no fim precisar ser O(1), por exemplo ao enfileirar na fila. Previsto para a M08; até lá, `lse_inserir_fim` percorre a lista (O(n)).

## M02 — Decisões de memória e encapsulamento
- **Representação opaca:** `t_elem` e os campos de `struct lse` ficam somente em `src/lse.c`; `include/lse.h` expõe apenas `typedef struct lse t_lse`. Os módulos clientes (pilha, fila, miniplayer) não acessam nós diretamente.
- **Por que `void *carga`:** a LSE é genérica e não conhece o tipo armazenado (`t_musica`, inteiros nos testes etc.). Ela só guarda e devolve o ponteiro.
- **Dono das cargas:** a lista não sabe o tipo das cargas; quem chama `lse_destruir` passa a função que as destrói (ou `NULL` para não tocar nelas).
- **Falha de alocação:** `lse_criar` devolve `NULL` em vez de acessar memória inválida; o chamador decide como reagir.
- **Entradas `NULL`:** `lse_tamanho`, `lse_primeiro` e `lse_destruir` aceitam `NULL` sem falhar (programação defensiva).
- **Ponteiro `fim`:** continua não usado; previsto como otimização opcional na M08.


## M03 — Encadeamento e inserção no início
Desenho após inserir `&a`, depois `&b`, depois `&c` (o último inserido fica na frente):

```
lista -> inicio -> [carga=&c | prox] -> [carga=&b | prox] -> [carga=&a | prox=NULL]
         tamanho = 3
```

- **Como a inserção funciona:** `lse_inserir_inicio` aloca um `t_elem`, guarda a carga, faz o `prox` do novo nó apontar para o antigo `inicio` e só depois atualiza `inicio` para o novo nó. Essa ordem importa: se `inicio` fosse trocado antes, a lista antiga seria perdida.
- **Percurso:** `lse_percorrer` anda de `inicio` até `NULL` e chama o callback com a carga de cada nó, sem expor `t_elem` ao chamador.
- **Quem libera o nó:** a própria LSE, dentro de `lse_destruir`.
- **Quem libera a carga:** quem usa a lista. A LSE só chama a função `destruir_carga` recebida; com `NULL`, as cargas não são tocadas (por exemplo, variáveis automáticas na pilha).
- **Carga `NULL`:** aceita. O nó existe e conta no `tamanho`.
- **Falha de alocação:** `lse_inserir_inicio` devolve `0` e a lista fica como estava.
- **Encapsulamento:** `t_elem` continua somente em `src/lse.c`; nenhum módulo cliente acessa os nós diretamente.

## M04 — Inserção no fim, busca e remoção

Nesta missão a LSE continua sem ponteiro `fim`. Por isso inserir no fim, buscar e remover por chave percorrem a cadeia (O(n)); remover do início é O(1). Nos desenhos, `[x]` é um nó e `NULL` é o fim da cadeia.

### Inserção no fim
`lse_inserir_fim` aloca o nó, confere o `malloc`, guarda a carga e coloca `prox = NULL`. Depois liga o nó ao final:

```
lista vazia:     inicio -> NULL                      tamanho = 0
inserir a:       inicio -> [a] -> NULL               tamanho = 1   (inicio mudou)
inserir b:       inicio -> [a] -> [b] -> NULL        tamanho = 2   (prox do último mudou)
inserir c:       inicio -> [a] -> [b] -> [c] -> NULL tamanho = 3   (prox do último mudou)
```

- Lista vazia: o único ponteiro que muda é `inicio`.
- Lista com elementos: anda até o último nó (aquele com `prox == NULL`) e só o `prox` dele muda.
- Se o `malloc` falhar, nada é ligado e a lista fica como estava.

### Busca
`lse_buscar` anda de `inicio` até `NULL` chamando `comparar(carga, chave)` em cada nó e devolve a **primeira** carga que der `0`. Nenhum ponteiro muda. Se terminar sem achar, devolve `NULL`.

### Remoção: o que muda em cada caso

**Lista vazia:** `inicio` já é `NULL`; nada a remover, devolve `NULL` e nada muda.

**Lista com um nó** (`inicio -> [a] -> NULL`), removendo `a`:

```
antes:   inicio -> [a] -> NULL        tamanho = 1
depois:  inicio -> NULL               tamanho = 0     (nó de a liberado, carga &a devolvida)
```
Muda `inicio` (passa a ser `a->prox`, que é `NULL`) e `tamanho`.

**Lista com três nós** (`inicio -> [a] -> [b] -> [c] -> NULL`):

```
remover a (início):
  antes:   inicio -> [a] -> [b] -> [c] -> NULL
  depois:  inicio -------> [b] -> [c] -> NULL       muda: inicio

remover b (meio):
  antes:   inicio -> [a] -> [b] -> [c] -> NULL
  depois:  inicio -> [a] --------> [c] -> NULL      muda: prox de a

remover c (fim):
  antes:   inicio -> [a] -> [b] -> [c] -> NULL
  depois:  inicio -> [a] -> [b] -> NULL             muda: prox de b (passa a ser NULL)
```

Resumo dos ponteiros alterados:

| Caso | Ponteiro alterado | Novo valor |
|---|---|---|
| Remover o primeiro nó | `inicio` | `primeiro->prox` |
| Remover nó do meio | `anterior->prox` | `removido->prox` |
| Remover o último nó | `anterior->prox` | `NULL` |
| Remover o único nó | `inicio` | `NULL` (e `tamanho` volta a 0) |

Em todos os casos o `tamanho` diminui em 1 e o nó removido é liberado.

### Ordem das operações na remoção
1. Percorrer a lista guardando o nó `atual` e o `anterior`.
2. Ao achar a chave, **religar a cadeia primeiro** (`inicio` ou `anterior->prox`).
3. **Guardar a carga** do nó numa variável local.
4. Só então liberar o nó (`free`) e diminuir `tamanho`.
5. Devolver a carga guardada.

Essa ordem importa: depois do `free` não se pode mais ler `atual->carga` nem `atual->prox`, senão haveria acesso a memória já liberada.

### Remoção do início
`lse_remover_inicio` não precisa de busca: guarda o primeiro nó, move `inicio` para `inicio->prox`, guarda a carga, libera o nó e devolve a carga (O(1)). Lista vazia ou `NULL`: devolve `NULL`.

### Chave duplicada
`lse_buscar` e `lse_remover` agem só sobre a **primeira** ocorrência. Com `a` e `b` valendo 5 em `a -> b -> c`, remover a chave 5 retira `a` e mantém `b`.

### Memória e invariantes
- **Memória:** remover libera só o nó; a carga volta para quem chamou, que decide se libera. `lse_destruir` só libera cargas se receber uma função destruidora.
- **Callback `t_comparador`:** a LSE não conhece `t_musica`; as músicas são comparadas por `id` em funções fora de `lse.c`.
- **Invariantes preservadas:** `tamanho` sempre igual ao número de nós alcançáveis; `tamanho == 0` só quando `inicio == NULL`; o último nó aponta para `NULL`; sem ciclos.
- **Limitação:** sem ponteiro `fim`, inserir no fim custa O(n). O ponteiro `fim` fica para a M08.

## M05 — Inserção ordenada

Nesta missão a LSE continua sem ponteiro `fim`. `lse_inserir_ordenado` percorre a cadeia com dois ponteiros auxiliares até achar a posição do novo nó. Nos desenhos, `[x]` é um nó e `NULL` é o fim da cadeia.

### Os três ponteiros
- `novo`: o nó recém-criado com `malloc`, que guarda a carga nova.
- `atual`: começa em `inicio` e avança enquanto `comparar(atual->carga, carga_nova) <= 0`.
- `anterior`: o nó logo antes de `atual`. Começa em `NULL`, porque antes do primeiro nó não há ninguém.

Quando o laço para, `novo` é encaixado entre `anterior` e `atual`.

### Pseudocódigo
```
lse_inserir_ordenado(lista, carga, comparar):
    se lista == NULL ou comparar == NULL:
        devolver 0
    novo = alocar nó
    se alocação falhou:
        devolver 0                      (a lista não foi tocada)
    novo.carga = carga
    anterior = NULL
    atual = lista.inicio
    enquanto atual != NULL e comparar(atual.carga, carga) <= 0:
        anterior = atual
        atual = atual.prox
    novo.prox = atual
    se anterior == NULL:
        lista.inicio = novo             (início ou lista vazia)
    senão:
        anterior.prox = novo            (meio ou fim)
    lista.tamanho = lista.tamanho + 1
    devolver 1
```

### Os quatro casos
Em todos os desenhos, inserimos a chave 20.

**1) Lista vazia**
```
antes:   inicio -> NULL                anterior = NULL, atual = NULL
depois:  inicio -> [20] -> NULL        tamanho = 1
```
O laço nem executa. Ligações: `novo->prox = atual (NULL)` e `inicio = novo`, porque `anterior == NULL`.

**2) Início** (lista `30 -> 40`)
```
antes:   inicio -> [30] -> [40] -> NULL
                    ^
                  atual              anterior = NULL
         comparar(30, 20) > 0  => o laço para sem avançar

depois:  inicio -> [20] -> [30] -> [40] -> NULL
```
Ligações: `novo->prox = atual` e `inicio = novo`, porque `anterior == NULL`.

**3) Meio** (lista `10 -> 30 -> 40`)
```
passo 1: inicio -> [10] -> [30] -> [40] -> NULL
                    ^
                  atual              anterior = NULL
         comparar(10, 20) < 0  => avança

passo 2: inicio -> [10] -> [30] -> [40] -> NULL
                    ^        ^
                anterior   atual
         comparar(30, 20) > 0  => o laço para

depois:  inicio -> [10] -> [20] -> [30] -> [40] -> NULL
```
Ligações: `novo->prox = atual` e `anterior->prox = novo`.

**4) Fim** (lista `10 -> 15`)
```
antes:   inicio -> [10] -> [15] -> NULL
                              ^       ^
                          anterior   atual = NULL

depois:  inicio -> [10] -> [15] -> [20] -> NULL
```
Ligações: `novo->prox = atual (NULL)` e `anterior->prox = novo`.

### Resumo dos ponteiros alterados
| Caso | Ponteiros alterados | Novos valores |
|---|---|---|
| Lista vazia | `novo->prox`, `inicio` | `NULL`, `novo` |
| Início | `novo->prox`, `inicio` | antigo primeiro, `novo` |
| Meio | `novo->prox`, `anterior->prox` | `atual`, `novo` |
| Fim | `novo->prox`, `anterior->prox` | `NULL`, `novo` |

Em todos os casos `tamanho` aumenta em 1.

### Ordem das ligações
1. Primeiro `novo->prox = atual`.
2. Depois `inicio = novo` ou `anterior->prox = novo`.

Essa ordem importa: se `anterior->prox` fosse alterado antes, o resto da lista (`atual` em diante) ficaria inacessível.

### Empates (estabilidade)
O laço usa `<= 0`, então ele continua andando enquanto a carga existente for menor **ou igual** à nova. O novo elemento fica depois de todos os que têm a mesma chave:
```
lista:   10 -> 20(a) -> 20(b) -> 30        inserir 20(novo)
comparar(20a, 20) == 0  => avança
comparar(20b, 20) == 0  => avança
comparar(30,  20)  > 0  => para
depois:  10 -> 20(a) -> 20(b) -> 20(novo) -> 30
```
Se o laço usasse `< 0`, o novo entraria **antes** dos iguais e a ordem de chegada se inverteria. O teste `teste_duplicados_estaveis` verifica essa decisão.

### Complexidade
- **Tempo:** O(n) no pior caso, quando o novo é maior ou igual a todos e o laço percorre a lista inteira (inserção no fim). No melhor caso (novo menor que o primeiro) é O(1). Inserir no início sem ordem, `lse_inserir_inicio`, é sempre O(1), porque não precisa procurar a posição.
- **Espaço:** O(1) extra: só um nó novo e dois ponteiros auxiliares (`anterior` e `atual`). A carga não é copiada.

### Memória e invariantes
- **Memória:** a função aloca apenas o nó (`t_elem`) e confere o `malloc` antes de mexer na lista. A carga não é copiada nem liberada pela lista; continua pertencendo a quem a inseriu.
- **Encapsulamento:** `t_elem` continua privado de `src/lse.c`; o cabeçalho `include/lse.h` não foi alterado e `lse.c` não depende de `t_musica`.
- **Comparador genérico:** o critério de ordem vem de fora, pelo `t_comparador`. Trocar de `id` para título ou duração exige só outra função de comparação, sem mexer em `lse.c`.
- **Invariantes preservadas:** `tamanho` igual ao número de nós alcançáveis; `tamanho == 0` só quando `inicio == NULL`; o último nó aponta para `NULL`; sem ciclos; nenhum nó inacessível.
- **Pré-condição:** a lista precisa estar ordenada pelo mesmo critério. A função não verifica nem corrige isso.

## M06 — Pilha por composição

### Relação de composição
A pilha **tem uma** lista: `struct pilha { t_lse *lista; };`, privada em `src/pilha.c`. O cabeçalho `include/pilha.h` expõe só `typedef struct pilha t_pilha`, então quem usa a pilha não enxerga a lista. A pilha não tem nós próprios: o encadeamento continua todo dentro da LSE, e `pilha.c` usa apenas a interface pública de `lse.h`, sem acessar `t_elem` nem os campos de `t_lse`.

```
t_pilha (malloc em pilha_criar)
   └── t_lse (lse_criar)
         └── nós t_elem (alocados pela LSE)
               └── carga (pertence a quem a inseriu)
```

### Composição × duplicação
Uma primeira versão de `pilha.c` redeclarava `t_elem` e montava um encadeamento próprio (`struct pilha { t_elem *topo; }`). Isso duplica código que já está testado na LSE e quebra o encapsulamento. Voltamos ao campo `t_lse *lista`, previsto no kit, para que a pilha só repasse o trabalho à lista.

### Criação e falha parcial
`pilha_criar` faz duas alocações, uma de cada vez:
1. `lse_criar()`. Se falhar, nada foi alocado ainda e a função devolve `NULL`.
2. `malloc` do `t_pilha`. Se falhar, a lista do passo 1 já existe e seria perdida, então ela é liberada com `lse_destruir(lista, NULL)` antes de devolver `NULL`.

Regra usada: em uma falha, libera-se o que **deu certo antes**, nunca o ponteiro que acabou de falhar (que é `NULL`). A lista é liberada com `lse_destruir`, e não com `free`, porque quem a criou foi a LSE e o tipo é opaco. O callback é `NULL` porque a lista ainda está vazia.

### Destruição e propriedade das cargas
`pilha_destruir(p, d)` libera primeiro a lista, com `lse_destruir(p->lista, d)`, e depois o objeto pilha, com `free(p)`. A ordem importa: depois de `free(p)` não é mais possível ler `p->lista`.

A pilha não decide sozinha o destino das cargas. Ela repassa o callback `d` sem alterá-lo:
- `d == NULL`: só nós, lista e pilha são liberados; as cargas ficam intactas. É o caso do futuro histórico, em que as músicas pertencem à biblioteca e a pilha guarda apenas referências emprestadas.
- `d != NULL`: a LSE chama `d(carga)` para cada carga ainda armazenada. Só é seguro quando a pilha é a dona exclusiva das cargas.

Com `p == NULL` a função não faz nada (`free(NULL)` é permitido em C).

### Empilhar e desempilhar
O topo é o **início** da lista: `pilha_empilhar` delega para `lse_inserir_inicio` e `pilha_desempilhar` para `lse_remover_inicio`. As duas mexem só em `inicio`, então são O(1). Usar o fim da LSE seria pior: sem ponteiro para o penúltimo nó, remover no fim exige percorrer a lista (O(n)). Desempilhar devolve a carga sem liberá-la.

### Topo
O último empilhado fica no início da lista, então o topo é a primeira carga: `pilha_topo` devolve `lse_primeiro(p->lista)`. É só consulta (a carga não é removida, por isso o `const`); devolve `NULL` com pilha vazia ou `NULL`.

### Complexidade
- `pilha_criar`: O(1) em tempo e espaço.
- `pilha_empilhar` e `pilha_desempilhar`: O(1), porque só alteram o início da lista.
- `pilha_topo`: O(1), porque `lse_primeiro` só lê o início.
- `pilha_destruir`: O(n) em tempo, com n cargas armazenadas, porque `lse_destruir` percorre todos os nós (sem contar o custo do callback); espaço extra O(1).

### Estado da pilha passo a passo (atividade 1)
O topo da pilha é o **início** da lista. Nos desenhos, a lista é lida da esquerda para a direita, e o primeiro nó é o topo. `[x]` é um nó e `NULL` é o fim da cadeia.

```
começo:            inicio -> NULL                        pilha vazia

empilhar A:        inicio -> [A] -> NULL                 topo = A
empilhar B:        inicio -> [B] -> [A] -> NULL          topo = B
empilhar C:        inicio -> [C] -> [B] -> [A] -> NULL   topo = C

consultar topo:    devolve C                             nada muda
                   inicio -> [C] -> [B] -> [A] -> NULL

desempilhar:       devolve C (o nó de C é liberado, a carga não)
                   inicio -> [B] -> [A] -> NULL          topo = B

empilhar D:        inicio -> [D] -> [B] -> [A] -> NULL   topo = D
```

O mesmo estado como pilha (o topo fica em cima):
```
depois de A, B, C:       depois de desempilhar:     depois de empilhar D:
      | C |  <- topo            | B |  <- topo            | D |  <- topo
      | B |                     | A |                     | B |
      | A |                                               | A |
```

**Ordem de saída restante:** D, B, A (o último a entrar é o primeiro a sair). Depois do A, `pilha_desempilhar` devolve `NULL`, porque a pilha está vazia.

### Ponteiros alterados em cada operação
| Operação | Ponteiros alterados | Custo |
|---|---|---|
| `pilha_empilhar` | o novo nó passa a apontar para o antigo primeiro, e `inicio` passa a apontar para o novo nó | O(1) |
| `pilha_desempilhar` | `inicio` passa a apontar para o segundo nó (e o primeiro nó é liberado) | O(1) |
| `pilha_topo` | nenhum (só lê `inicio`) | O(1) |

Esse desenho é o mesmo cenário do teste `teste_cenario_enunciado` (T28), que confere cada um desses passos.

## M07 — Histórico e navegação (player)

O `player` controla a navegação entre músicas com **duas pilhas independentes** da M06: o `historico` (músicas já tocadas) e o `avanco` (músicas que podem ser retomadas com "avançar"). A representação é privada em `src/player.c`; `include/player.h` expõe só `typedef struct player t_player`.

### Relação de composição
```
t_player (malloc em player_criar)
   ├── atual      -> t_musica *   (referência, pertence ao chamador/biblioteca)
   ├── historico  -> t_pilha      (pilha_criar)
   └── avanco     -> t_pilha      (pilha_criar)
                       └── t_lse -> nós t_elem -> referências a t_musica
```
O `player.c` usa apenas a interface pública de `pilha.h`: não acessa `t_elem`, nem `t_lse`, nem os campos da pilha. Nenhuma música é copiada: as pilhas guardam **ponteiros** para músicas que pertencem a outro módulo (a biblioteca, ou o chamador nos testes).

### Exemplo de execução, passo a passo
As pilhas são mostradas da base para o topo (o topo é o último elemento).
```
ação              histórico   atual   avanço
criar             —           —       —
reproduzir A      —           A       —
reproduzir B      A           B       —
reproduzir C      A,B         C       —
anterior          A           B       C
anterior          —           A       C,B
avançar           A           B       C
reproduzir D      A,B         D       —       (o avanço é esvaziado)
```
- **Reproduzir** empilha a música atual no histórico, seleciona a nova e esvazia o avanço (a ramificação descarta o "futuro"). A primeira reprodução não empilha `NULL`.
- **Anterior** passa a atual para o avanço e recupera o topo do histórico.
- **Avançar** faz o inverso: passa a atual para o histórico e recupera o topo do avanço.
- Reproduzir **a mesma referência** que já é a atual é sucesso sem alteração, e preserva o avanço.

### Ordem das operações em `anterior` e `avançar`
1. **Consultar** o topo da origem com `pilha_topo`, sem removê-lo. Se estiver vazia, devolve `0` sem alterar nada.
2. **Empilhar** a música atual na pilha de destino com `pilha_empilhar`. É a única etapa que aloca memória e, portanto, a única que pode falhar. Se falhar, devolve `0` e o estado continua intacto.
3. Só então **desempilhar** a origem com `pilha_desempilhar` e atribuir `atual`. Essas duas etapas não alocam e não falham.

Se a ordem fosse "remover da origem e depois empilhar no destino", uma falha de alocação no segundo passo faria a música ser perdida (já saiu da origem e não entrou no destino). Consultar antes e efetivar depois evita isso.

### Análise de falhas de alocação
| Operação | Onde pode falhar | Estado depois da falha |
|---|---|---|
| `player_criar` | `malloc` do `t_player`; `pilha_criar` do histórico; `pilha_criar` do avanço | Devolve `NULL`. Cada falha libera o que já tinha sido criado (se o avanço falha, o histórico é destruído e o `t_player` liberado). |
| `player_reproduzir` | `pilha_empilhar` da música atual no histórico | Devolve `0` antes de alterar `atual` e antes de esvaziar o avanço. |
| `player_anterior` | `pilha_empilhar` da atual no avanço | Devolve `0`; o histórico e a música atual ficam intactos (o topo só foi consultado). |
| `player_avancar` | `pilha_empilhar` da atual no histórico | Devolve `0`; o avanço e a música atual ficam intactos. |

As falhas de `pilha_criar` e de `pilha_empilhar` são simuladas por `tests/test_player_falha.c`, que usa uma pilha falsa com falhas programáveis. A falha do primeiro `malloc` (o do próprio `t_player`) não é simulada; no código, ela devolve `NULL` antes de qualquer outra alocação.

### Propriedade das músicas
O `player` nunca libera músicas: `player_destruir` chama `pilha_destruir(..., NULL)` nas duas pilhas, e o callback `NULL` deixa as cargas intactas. O `player` também não armazena `NULL` nas pilhas: a primeira reprodução não empilha a música atual (que é `NULL`) e `player_reproduzir` rejeita música `NULL`.

A exclusão segura de uma música (retirá-la das pilhas antes de liberá-la) fica para uma missão posterior. Enquanto isso, o chamador não deve excluir músicas que ainda estejam referenciadas pelo controlador.

### Invariantes
- `atual == NULL` se, e somente se, nenhuma música foi reproduzida; nesse caso as duas pilhas estão vazias.
- As pilhas nunca contêm `NULL`.
- A mesma música pode aparecer em mais de uma posição do histórico (por exemplo, reproduzir A, B, A, C deixa `A,B,A` no histórico), porque só se compara a nova música com a atual.
- Uma música pode estar ao mesmo tempo como `atual` e dentro de uma das pilhas.

### Complexidade
- `player_criar` e `player_atual`: O(1).
- `player_anterior` e `player_avancar`: O(1), porque só consultam, empilham e desempilham o topo (todas O(1) na pilha, que delega para o início da lista).
- `player_reproduzir`: O(k), com k o tamanho do avanço, porque esvazia o avanço desempilhando um a um (o empilhar no histórico é O(1)). Sem ramificação (avanço vazio), custa O(1).
- `player_destruir`: O(h + k), com h o tamanho do histórico e k o do avanço, pois `pilha_destruir` percorre os nós; o custo do callback não conta, e as músicas não são tocadas.

## M08 — Fila por composição e LSE com ponteiro `fim`

### Relação de composição
A fila **tem uma** lista: `struct fila { t_lse *lista; };`, privada em `src/fila.c`. O cabeçalho `include/fila.h` expõe só `typedef struct fila t_fila`, então quem usa a fila não enxerga a lista. A fila não tem nós próprios: o encadeamento continua todo dentro da LSE, e `fila.c` usa apenas a interface pública de `lse.h`, sem acessar `t_elem` nem os campos de `t_lse`. É a mesma ideia da pilha (M06).

````
t_fila (malloc em fila_criar)
    └── t_lse (lse_criar)
            └── nós t_elem (alocados pela LSE)
                    └── carga (pertence a quem a inseriu)
````

Cada operação da fila é delegada a uma operação da LSE:

| Operação da fila | Operação da LSE | Observação |
|---|---|---|
| `fila_criar` | `lse_criar` | mais o `malloc` do `t_fila` |
| `fila_enfileirar` | `lse_inserir_fim` | entra no fim da lista |
| `fila_desenfileirar` | `lse_remover_inicio` | sai do início da lista |
| `fila_frente` | `lse_primeiro` | lê o início sem remover |
| `fila_destruir` | `lse_destruir` | depois, `free` do `t_fila` |

### Por que enfileirar no fim e desenfileirar no início
A fila é FIFO: o primeiro a entrar é o primeiro a sair. Na lista simplesmente encadeada, o início é o lado onde remover custa O(1). Já remover o **último** nó exigiria achar o anterior, o que custa O(n) mesmo com o ponteiro `fim`. Por isso o certo é enfileirar no fim e desenfileirar no início, e é para o fim ficar barato que a LSE ganha o ponteiro `fim` (abaixo). Na pilha (M06) as duas operações eram no início; na fila, não.

### Criação e falha parcial
`fila_criar` faz duas alocações, uma de cada vez:
1. `malloc` do `t_fila`. Se falhar, nada foi alocado ainda e a função devolve `NULL`.
2. `lse_criar()`. Se falhar, o `t_fila` do passo 1 já existe e seria perdido, então ele é liberado com `free` antes de devolver `NULL`.

Regra usada (a mesma da pilha): em uma falha, libera-se o que **deu certo antes**, nunca o ponteiro que acabou de falhar (que é `NULL`). O `t_fila` é liberado com `free` porque quem o criou foi o próprio `fila.c`.

### Destruição e propriedade das cargas
`fila_destruir(f, d)` não faz nada se `f` for `NULL`. Caso contrário, destrói **primeiro a lista** (`lse_destruir(f->lista, d)`) e **depois** libera o `t_fila` (`free(f)`), porque o ponteiro da lista está guardado dentro da fila. A fila e a lista são donas apenas dos nós. Se `d` for `NULL`, só os nós são liberados; se houver callback, ele é chamado em cada carga que ainda estiver na fila. `fila_desenfileirar` devolve a carga **sem liberá-la**: quem desenfileira passa a cuidar dela.

### O ponteiro `fim` na LSE (etapa B)
Para o enfileirar não percorrer a lista, a `struct lse` (privada em `src/lse.c`) ganhou um campo:
````
struct lse {
    t_elem *inicio;
    t_elem *fim;      /* último nó; NULL se vazia */
    int tamanho;
};
````
Invariantes, que toda operação que altera a lista precisa preservar:
- lista vazia: `inicio == NULL`, `fim == NULL` e `tamanho == 0`;
- lista não vazia: `fim` é alcançável a partir de `inicio` e `fim->prox == NULL`;
- lista com um nó: `inicio == fim`;
- o número de nós alcançáveis a partir de `inicio` é igual a `tamanho`.

`include/lse.h` não mudou: o `fim` é detalhe interno, então a pilha, o player e os testes anteriores continuam funcionando sem alteração. Foram revisadas todas as operações que alteram a lista (`lse_criar`, `lse_inserir_inicio`, `lse_inserir_fim`, `lse_inserir_ordenado`, `lse_remover_inicio`, `lse_remover` e `lse_destruir`); a tabela de quando cada uma atualiza o `fim` está no `relatorio-testes.md` (M08).

### Estado da fila passo a passo (atividade 1)
Sequência: criar a fila, enfileirar A, B e C, desenfileirar duas vezes e enfileirar D. As setas mostram os ponteiros `inicio` e `fim` da lista interna.

1. `fila_criar`: lista vazia, `tamanho = 0`.
````
inicio -> NULL
fim    -> NULL
````
2. `fila_enfileirar(A)`: lista vazia, então `inicio` e `fim` apontam para o novo nó. `tamanho = 1`.
````
inicio -> [A] -> NULL
           ^
fim -------+
````
3. `fila_enfileirar(B)`: `A->prox = B` e `fim` passa a apontar para B. `tamanho = 2`.
````
inicio -> [A] -> [B] -> NULL
                  ^
fim --------------+
````
4. `fila_enfileirar(C)`: `B->prox = C` e `fim` passa a apontar para C. `tamanho = 3`. Frente = A.
````
inicio -> [A] -> [B] -> [C] -> NULL
                         ^
fim ---------------------+
````
5. `fila_desenfileirar` devolve A: `inicio` avança para B; `fim` continua em C. `tamanho = 2`.
````
inicio -> [B] -> [C] -> NULL
                  ^
fim --------------+
````
6. `fila_desenfileirar` devolve B: `inicio` avança para C e passa a ser igual a `fim` (lista com um nó). `tamanho = 1`.
````
inicio -> [C] -> NULL
           ^
fim -------+
````
7. `fila_enfileirar(D)`: `C->prox = D` e `fim` passa a apontar para D. `tamanho = 2`. Ordem de saída daqui em diante: C, depois D.
````
inicio -> [C] -> [D] -> NULL
                  ^
fim --------------+
````
Se, em seguida, C e D fossem desenfileirados, ao remover o último nó a LSE zera também o `fim` (`inicio == NULL` e `fim == NULL`), voltando ao estado do passo 1.

### Invariantes da fila
- `f != NULL` e `f->lista != NULL` em qualquer fila válida criada por `fila_criar`.
- A ordem da fila é a ordem da lista: a frente é o primeiro nó; o próximo a entrar vai depois do último.
- Uma fila vazia tem `fila_frente` e `fila_desenfileirar` devolvendo `NULL`; como `NULL` também pode ser uma carga inserida, quem precisa distinguir deve guardar cargas não nulas.

### Complexidade
| Operação | Antes (LSE sem `fim`) | Depois (LSE com `fim`) | Motivo |
|---|---|---|---|
| `fila_criar` | O(1) | O(1) | duas alocações |
| `fila_enfileirar` (`lse_inserir_fim`) | O(n) | **O(1)** | antes percorria a lista até o último nó; agora liga direto em `fim` |
| `fila_desenfileirar` | O(1) | O(1) | remove o início |
| `fila_frente` | O(1) | O(1) | lê o início |
| `fila_destruir` | O(n) | O(n) | libera cada nó (e chama o callback em cada carga restante) |
| `lse_inserir_ordenado` | O(n) | O(n) | precisa achar a posição |
| `lse_remover` (por chave) | O(n) | O(n) | precisa achar o nó |

O custo da otimização é um ponteiro a mais por lista e a obrigação de cada operação que altera a lista manter o `fim` correto. O ganho é que enfileirar passou de O(n) para O(1), sem mudar a interface pública da LSE.
## M09 — Fila de reprodução no player

O `player` da M07 ganhou uma terceira estrutura: a **fila de reprodução** da M08 (`t_fila *reproducao`), com as músicas que o usuário pediu para tocar em seguida. As pilhas continuam cuidando da **navegação** (voltar e avançar no que já foi tocado). A fila cuida do **que vem depois**. São mecanismos independentes: `player_anterior` e `player_avancar` não consomem a fila, e `player_proximo` não lê as pilhas.

### Relação de composição
```
t_player (malloc em player_criar)
   ├── atual       -> t_musica *   (referência, pertence à biblioteca)
   ├── historico   -> t_pilha      (pilha_criar)
   ├── avanco      -> t_pilha      (pilha_criar)
   └── reproducao  -> t_fila       (fila_criar)
                        └── t_lse (com fim) -> nós t_elem -> referências a t_musica
```
O `player.c` usa só as interfaces públicas de `pilha.h` e `fila.h`. Não acessa os campos da fila nem a LSE dentro dela. `include/player.h` continua expondo só `typedef struct player t_player`.

### Operações novas
- **`player_enfileirar(p, m)`**: põe a referência `m` no fim da fila (`fila_enfileirar`). Não mexe em `atual` nem nas pilhas. Rejeita `p` ou `m` nulos, para que a fila nunca guarde `NULL`. Duplicatas são permitidas: a mesma música pode entrar várias vezes.
- **`player_proxima(p)`**: só **consulta** a frente (`fila_frente`), sem retirar. Por isso recebe `const t_player *`.
- **`player_proximo(p)`**: toca a frente da fila e a retira. A reprodução segue o contrato de `player_reproduzir` da M07, então empilha a atual no histórico e esvazia o avanço.

### Exemplo de execução, passo a passo
Histórico e avanço da base para o topo; fila da frente para o fim.
```
ação              histórico   atual   avanço   fila
reproduzir A      —           A       —        —
enfileirar B, C   —           A       —        B,C
próximo           A           B       —        C
anterior          —           A       B        C      (a fila não muda)
próximo           A           C       —        —      (o avanço B é descartado)
avançar           A           C       —        —      (falha: avanço vazio)
```
O último `avançar` falha porque **avançar no histórico não é consumir a fila**: depois do segundo `próximo`, o avanço ficou vazio. Ter músicas na fila não mudaria esse resultado.

### Ordem das operações em `player_proximo`
1. **Consultar** a frente com `fila_frente`, sem retirar. Se a fila estiver vazia, devolve `0` sem alterar nada.
2. **Reproduzir** essa música com `player_reproduzir`. É a única etapa que pode falhar (ao empilhar a atual no histórico). Se falhar, devolve `0`, e a fila, a atual e as pilhas ficam intactas.
3. Só então **desenfileirar** com `fila_desenfileirar`, que não aloca e não falha.

Se a ordem fosse "desenfileirar e depois reproduzir", uma falha de alocação no passo 2 faria a música sair da fila sem ser tocada, e ela se perderia. É a mesma ideia de `anterior` e `avançar` na M07: primeiro consultar, depois efetivar.

Quando a frente da fila já é a música atual, `player_reproduzir` devolve sucesso sem alterar nada. Então `player_proximo` apenas consome essa entrada da fila, sem mexer no histórico nem no avanço.

### Criação e falha parcial
`player_criar` faz quatro alocações, uma de cada vez. Em cada falha libera só o que **já tinha dado certo**:

| Falha em | Já existe | O que é liberado |
|---|---|---|
| `malloc` do `t_player` | nada | nada; devolve `NULL` |
| `pilha_criar` (histórico) | `t_player` | `free(p)` |
| `pilha_criar` (avanço) | `t_player`, histórico | `pilha_destruir(historico, NULL)` e `free(p)` |
| `fila_criar` (M09) | `t_player`, histórico, avanço | `pilha_destruir` nas duas pilhas (com `NULL`) e `free(p)` |

O ponteiro que acabou de falhar é `NULL`, então não há nada dele para destruir. Chamar `fila_destruir(NULL, ...)` nesse ponto não faria nada, e esquecer as pilhas deixaria memória sem dono (vazamento).

### Destruição e propriedade das músicas
`player_destruir` destrói as três estruturas (`pilha_destruir` no histórico e no avanço, `fila_destruir` na fila), todas com destruidor `NULL`, e depois faz `free(p)`. O `NULL` diz para liberar só os nós e não tocar nas cargas, porque **as músicas pertencem à biblioteca**: quem cria a carga é quem a libera. Se o player liberasse as músicas:
- a biblioteca ficaria com ponteiros inválidos (*use-after-free*);
- a biblioteca liberaria as mesmas músicas de novo (*double free*);
- uma música duplicada na fila, ou presente ao mesmo tempo na fila e no histórico, seria liberada mais de uma vez.

A exclusão de músicas da biblioteca continua fora do escopo: o chamador não deve excluir uma música que ainda esteja referenciada pelo player.

### Análise de falhas de alocação (operações novas)
| Operação | Onde pode falhar | Estado depois da falha |
|---|---|---|
| `player_criar` | `fila_criar` | Devolve `NULL`; as duas pilhas e o `t_player` são liberados. |
| `player_enfileirar` | `fila_enfileirar` (alocação do nó) | Devolve `0`; a fila, a atual e as pilhas ficam como estavam. |
| `player_proximo` | `pilha_empilhar` dentro de `player_reproduzir` | Devolve `0` antes de desenfileirar; a música continua na frente da fila. |
| `player_proxima` | não aloca | — |

Os testes do kit não simulam falha de alocação. `tests/test_player_falha.c` simula essas falhas com uma pilha e uma fila falsas (detalhes no `relatorio-testes.md`, M09).

### Invariantes
- As pilhas e a fila nunca contêm `NULL`.
- A ordem da fila é a ordem de `player_enfileirar`; só `player_proximo` retira entradas, e sempre uma por vez.
- `player_reproduzir`, `player_anterior` e `player_avancar` não alteram a fila.
- A mesma música pode estar ao mesmo tempo como `atual`, nas pilhas e na fila, e mais de uma vez na fila.

### Complexidade
| Operação | Custo | Motivo |
|---|---|---|
| `player_criar` | O(1) | quatro alocações |
| `player_enfileirar` | O(1) | `lse_inserir_fim` usa o ponteiro `fim` da M08 |
| `player_proxima` | O(1) | lê o início da lista |
| `player_proximo` | O(k + 1) | k entradas do avanço a esvaziar quando a música muda; consultar e desenfileirar são O(1) |
| `player_anterior`, `player_avancar` | O(1) | como na M07 |
| `player_destruir` | O(h + a + q) | h histórico, a avanço, q fila: cada nó é liberado, e as músicas não são tocadas |

Os custos assumem alocação em tempo constante.

## M10 — Persistência da biblioteca

O módulo `persistencia` (`include/persistencia.h` e `src/persistencia.c`) salva a biblioteca em um arquivo texto e a reconstrói em outra execução. **Só a biblioteca é persistida**: a fila, o histórico e a música atual do player não vão para o arquivo. Nada de ponteiros, nós ou imagens binárias de `struct` é gravado: o arquivo guarda apenas os dados de cada música.

### Onde o módulo se encaixa
```
aplicação / demonstração
        |
        v
  persistencia  ----> lse     (lse_criar, lse_percorrer, lse_inserir_fim, lse_destruir)
        |
        +-----------> musica  (t_musica, musica_criar, musica_destruir)
```
O módulo só usa as interfaces públicas da LSE e de `musica.h`; não conhece `t_elem` nem os campos privados da lista. O player, a pilha e a fila não participam da persistência. `include/lse.h` e `include/player.h` não mudaram.

### Formato do arquivo
Uma música por linha, na ordem da lista, com quatro campos separados por `;`:
```
1;Aquarela;Toquinho;240
2;Asa Branca;Luiz Gonzaga;180
```
- **id**: inteiro decimal dentro do intervalo de `int`; pode ser negativo. Ao carregar, o sinal `+` também é aceito.
- **título** e **artista**: de 1 a 79 bytes, sem `;`, CR, LF nem NUL. O limite de 79 existe porque `t_musica` guarda cada texto em um vetor de 80 bytes, com o `'\0'` no final. Nada é truncado.
- **duração**: inteiro decimal em segundos, não negativo.
- Ao salvar, cada linha termina em LF. Ao carregar, também são aceitos CRLF e a última linha sem quebra.
- Lista vazia vira um arquivo de **zero bytes**, e um arquivo de zero bytes vira lista vazia. Não há cabeçalho.
- Ordem e duplicatas são preservadas. Não há exigência de IDs únicos nesta missão.

Limites do formato: não existe escape, então um título com `;` ou com quebra de linha **não pode ser salvo**. Os limites contam bytes, não caracteres. Um registro válido ocupa, no máximo, 11 + 1 + 79 + 1 + 79 + 1 + 11 = 183 bytes, mais o CR de uma linha CRLF, o que cabe com folga no buffer de 256 bytes do carregar.

### Salvar (Etapa A): dois percursos e um contexto privado
`lse_percorrer` chama o callback só com a carga, sem argumento extra. Por isso o arquivo e o indicador de erro ficam em duas variáveis `static` do `persistencia.c` (`ctx_arquivo` e `ctx_erro`). Essa solução é **sequencial, não reentrante e não thread-safe**, e o contexto é reinicializado a cada chamada de `biblioteca_salvar`.

`biblioteca_salvar` faz, nesta ordem:
1. Rejeita lista `NULL`, caminho `NULL` e caminho vazio.
2. **Percurso de validação** (`validar`): confere todas as músicas (carga não nula, duração não negativa, título e artista válidos) **antes de abrir o arquivo**.
3. Abre o arquivo com `"w"`.
4. **Percurso de gravação** (`gravar`): um `fprintf` por música; depois do primeiro erro, não escreve mais.
5. Fecha com `fclose` e confere o retorno. Devolve `1` só se nenhuma escrita e o fechamento tiveram sucesso.

A validação vem antes do `fopen` porque o modo `"w"` apaga o conteúdo do arquivo. Se um registro inválido fosse descoberto durante a gravação, o arquivo antigo já teria sido destruído. Com a validação antes, um registro inválido faz a função devolver `0` **sem tocar no arquivo**. Um erro de E/S no meio da gravação (disco cheio, por exemplo) pode deixar o arquivo parcial; a substituição atômica (gravar em arquivo temporário e renomear) seria uma extensão opcional, que não fizemos.

### Carregar (Etapa B): linha, campos, números, música
Para cada linha do arquivo, `biblioteca_carregar` faz:
1. **`ler_linha`**: lê byte a byte com `fgetc` num buffer de 256 bytes. Rejeita linha com 256 bytes ou mais (sem contar o LF) e **NUL embutido** (que o `fgets` não permitiria detectar). Descarta o CR final, o que aceita CRLF, e aceita a última linha sem LF. Depois do laço, confere `ferror`.
2. **`separar_campos`**: troca cada `;` por `'\0'` e exige exatamente 4 campos. Campos vazios são preservados (viram strings vazias) e rejeitados nas etapas seguintes.
3. **`ler_int`** (id e duração): sinal opcional seguido de dígitos, sem espaços; `strtol` com `errno` zerado antes, verificação de `ERANGE`, consumo integral do texto e verificação do intervalo de `int`.
4. **`campo_valido`** (título e artista): a mesma função usada no salvar, para que as regras valham nos dois sentidos. A duração precisa ser não negativa.
5. **`musica_criar`**, só depois de tudo validado, e **`lse_inserir_fim`**, que preserva a ordem do arquivo e custa O(1) (ponteiro `fim` da M08).

### Limpeza em caso de erro
| Situação | O que o código faz |
|---|---|
| `fopen` falha | devolve `NULL` (nada foi alocado) |
| `lse_criar` falha | `fclose` e devolve `NULL` |
| linha inválida, linha longa, NUL embutido ou erro de leitura | marca o erro e para de ler |
| `musica_criar` falha | marca o erro e para de ler |
| `lse_inserir_fim` falha | `musica_destruir` na música (ela ainda não pertence à lista), marca o erro e para |
| `fclose` falha | marca o erro |
| qualquer erro marcado | `lse_destruir(biblioteca, musica_destruir)` libera a lista parcial e as músicas já inseridas; devolve `NULL` |

O arquivo é fechado em todos os caminhos depois do `fopen`.

### Propriedade das músicas
`biblioteca_carregar` devolve uma lista **proprietária**: quem a recebe a destrói com `lse_destruir(lista, musica_destruir)`. `biblioteca_salvar` só lê a lista e não altera a lista nem as músicas. O player continua guardando apenas referências às músicas da biblioteca.

### Troca da biblioteca na aplicação (`tests/demo_m10.c`)
Para substituir a biblioteca em uso por uma carregada de arquivo:
1. Carregar a **nova** biblioteca antes de mexer na antiga. Se falhar, biblioteca e player antigos ficam intactos.
2. Criar o **novo player vazio** antes de descartar o antigo. Se falhar, destruir a nova lista e preservar tudo o que era antigo.
3. Destruir o **player antigo** antes de liberar as músicas da biblioteca antiga: assim nenhuma referência do player sobrevive à música.
4. Só então destruir a biblioteca antiga e adotar a nova biblioteca e o novo player.

Ao sair, a aplicação salva a biblioteca (tratando o retorno), destrói o player e depois a biblioteca.

### Invariantes
- Depois de um `biblioteca_carregar` bem-sucedido, a lista tem as músicas na ordem do arquivo, e todas são válidas pelas regras do formato.
- Depois de um `biblioteca_carregar` com erro, nada vaza: não há lista, música nem arquivo aberto sobrando.
- `biblioteca_salvar` não altera a lista nem as músicas, e não abre o arquivo se houver um registro inválido.
- Nenhuma estrutura do player ou da fila é persistida.

### Complexidade
| Operação | Tempo | Memória auxiliar | Motivo |
|---|---|---|---|
| `biblioteca_salvar` | O(n) | O(1) | dois percursos e um `fprintf` por música, com registros de tamanho limitado |
| `biblioteca_carregar` | O(n) | O(1) além da lista carregada | cada linha cabe no buffer de 256 bytes; inserção no fim O(1) (M08) |

Os custos tratam n músicas de tamanho limitado e assumem alocação em tempo constante.

## M11 — Integração: a aplicação de terminal

A M11 não cria nenhum TAD novo. Ela reúne a biblioteca (LSE de músicas), o player (pilhas e fila, M07 a M09) e a persistência (M10) numa aplicação executável, `build/miniplayer`, controlada por **comandos digitados no terminal**. A reprodução é simulada: `selecionar` e `proximo` só mudam o estado do player e mostram a música. As interfaces e os contratos da M01 a M10 não foram alterados (confirmado pela regressão, T72).

### Onde a aplicação se encaixa
```
main.c
  |  miniplayer_exibir_apresentacao / criar / executar / destruir
  v
miniplayer.c  (sessão t_miniplayer, opaca)
  |
  +-- biblioteca : t_lse *      DONA das músicas (musica_destruir ao destruir a lista)
  |       (lse.h, musica.h)
  |
  +-- player     : t_player *   só REFERÊNCIAS às músicas da biblioteca
  |       (atual, histórico e avanço = pilhas; reprodução = fila; todas sobre lse.h)
  |
  +-- biblioteca_salvar / biblioteca_carregar   (persistencia.h)
```
A aplicação só usa as interfaces públicas dos módulos. A pilha e a fila continuam sendo compostas sobre a LSE (M06 e M08), o player continua sem conhecer a biblioteca nem a persistência, e quem liga as peças é o `miniplayer.c`.

### Por que comandos no terminal
O enunciado aceita menu ou roteiro de comandos. Escolhemos **comandos digitados** (como o MiniTube, do trabalho de Sistemas Operacionais), e o professor aprovou a ideia. Ela tem uma vantagem de teste: a mesma aplicação roda interativamente e também com a entrada redirecionada de um arquivo (`./build/miniplayer < roteiro.txt`), o que permite roteiros de sistema reproduzíveis (T67 a T70). O teste do professor (`test_m11.c`) verifica o fluxo pelas APIs, não pelo menu; os roteiros mostram o mesmo fluxo pela aplicação.

### Estrutura do `miniplayer.c`
- **Sessão:** `struct miniplayer { t_lse *biblioteca; t_player *player; }`, privada ao `.c`. O `miniplayer.h` expõe só `t_miniplayer`, `miniplayer_criar`, `miniplayer_destruir`, `miniplayer_comando`, `miniplayer_executar` e `miniplayer_exibir_apresentacao`.
- **Tabela de comandos:** um vetor `comandos[]` com nome, sintaxe, descrição e a função `cmd_xxx(t_miniplayer *, const char *args)`. O interpretador acha o comando pelo nome e chama a função; o comando `ajuda` imprime a própria tabela, então a ajuda nunca fica desatualizada. Acrescentar um comando é escrever a função e uma linha na tabela.
- **Resultado:** `MP_OK`, `MP_ERRO` (mensagem já impressa, sessão intacta) e `MP_SAIR` (só o `sair` encerra o laço).
- **Entrada:** `ler_entrada` usa `fgets` num buffer de 256 bytes (linha de até 254 caracteres). Linha maior é rejeitada com mensagem e o resto é descartado; o CR antes do LF é removido; o fim da entrada age como `sair`.
- **Organização do código para dois autores:** o arquivo tem seções separadas, marcadas **(João)** (biblioteca) e **(Romário)** (player e arquivos), tanto nas funções quanto na tabela. Assim cada um edita um trecho diferente e os `pull` não geram conflito.
- **Compilação:** o `Makefile` compila `$(wildcard src/*.c)`, então um módulo novo entra sem editar o Makefile.

### Fluxo de um comando
```
miniplayer_executar: mostra "miniplayer> " e lê uma linha (ler_entrada)
   -> miniplayer_comando: separa o 1º token (comando) do resto (argumentos)
        -> procura o nome em comandos[]  (desconhecido: mensagem + MP_ERRO)
        -> cmd_xxx(app, args)            (valida, age, imprime)  -> MP_OK / MP_ERRO / MP_SAIR
   -> só MP_SAIR encerra o laço
```

### Decisões técnicas (biblioteca)
- **Cadastrar valida tudo antes de criar a música.** `musica_criar` copia os textos com `strcpy` e não confere o tamanho; um título com mais de 79 bytes estouraria o vetor da música. Por isso o `cadastrar` separa os quatro campos, confere o limite de 79 bytes e o formato dos números, e só depois chama `musica_criar`. O código da M01 não foi tocado.
- **Rejeitar em vez de cortar.** Texto com mais de 79 bytes é rejeitado com mensagem (`título muito longo (80 bytes; máximo 79)`). Cortar mudaria o dado do usuário em silêncio, e a M10 já proíbe truncar: se um título cortado fosse salvo, o arquivo e a biblioteca divergiriam do que foi digitado.
- **Mesmas regras do arquivo.** O `cadastrar` usa o formato de uma linha do arquivo da M10 (`id;título;artista;duração`) e as mesmas regras de campo, então nada que a aplicação aceita deixa de poder ser salvo.
- **Ids duplicados.** O `cadastrar` recusa um id que já existe. Duplicatas só entram por arquivo (a M10 as permite). O `localizar` mostra **todas** as ocorrências com a posição e avisa; os comandos por id (`selecionar`, `enfileirar`) usam a **primeira** ocorrência, via `lse_buscar`. Assim o comportamento é previsível e documentado, e a posição (mostrada no `listar`) distingue as cópias.
- **Contexto dos percursos.** `lse_percorrer` chama o callback só com a carga, então `listar` e `localizar` guardam a posição e o id procurado em variáveis `static` do arquivo. Como na M10, a solução é sequencial, não reentrante e não thread-safe, e os contextos são reiniciados a cada comando.

### Decisão técnica (exclusão): não oferecida
O enunciado torna a exclusão opcional e exige que, se existir, preserve as referências. Uma música pode estar ao mesmo tempo como atual, no histórico, no avanço e na fila (até mais de uma vez), e o player não oferece como remover uma música dessas estruturas. Para excluir com segurança seria preciso varrer as quatro e remover cada referência, o que a API do player não permite. Decidimos **não oferecer exclusão**: nenhuma música referenciada pode ser liberada, e `remover`, `excluir`, `apagar` e `deletar` dão `comando desconhecido` (T63). É uma limitação assumida, registrada no relatório.

### Salvar e carregar na aplicação
- **`salvar [arquivo]`** chama `biblioteca_salvar`, que valida tudo antes de abrir o arquivo; em erro, o arquivo antigo é preservado.
- **`carregar [arquivo]`** troca a biblioteca preservando a sessão em qualquer falha:
  1. `biblioteca_carregar` cria a biblioteca nova (se falhar, nada mudou);
  2. `player_criar` cria o player novo vazio (se falhar, destrói a biblioteca nova);
  3. destrói o **player antigo**, que ainda referencia músicas da biblioteca antiga;
  4. destrói a **biblioteca antiga**;
  5. adota a biblioteca e o player novos.
- O caminho padrão é `data/biblioteca.txt` (relativo à pasta onde o programa roda). Esse arquivo é gerado pelo programa, por isso está no `.gitignore` e fora do repositório.
- Fila, histórico e música atual não são persistidos: depois do `carregar`, o player recomeça vazio.

### Destruição
`miniplayer_destruir` destrói o **player antes da biblioteca**: o player só tem referências, e a biblioteca libera as músicas. O `main` chama `miniplayer_destruir` depois do laço, então a sessão termina com tudo liberado (ASan e Valgrind-equivalente sem vazamentos, T73).

### Cenário obrigatório, passo a passo
O enunciado pede o fluxo com as músicas A, B e C. O quadro mostra o estado do player depois de cada comando (o topo das pilhas fica à direita; a frente da fila fica à esquerda). É o que `tests/roteiro_cenario_obrigatorio.txt` executa (T67).
| Comando | Atual | Histórico | Avanço | Fila | Saída |
|---|---|---|---|---|---|
| (início) | — | [] | [] | [] | |
| `selecionar 1` | A | [] | [] | [] | `Tocando: A` |
| `enfileirar 2` e `enfileirar 3` | A | [] | [] | [B, C] | `Enfileirada` ×2 |
| `proximo` | B | [A] | [] | [C] | `Tocando: B` |
| `anterior` | A | [] | [B] | [C] | `Tocando: A` |
| `proxima` | A | [] | [B] | [C] | `Próxima: C` (só consulta) |
| `avancar` | B | [A] | [] | [C] | `Tocando: B` |
| `anterior` | A | [] | [B] | [C] | `Tocando: A` |
| `proximo` | C | [A] | [] | [] | `Tocando: C` (o avanço é apagado) |
| `avancar` | C | [A] | [] | [] | `erro: não há música para avançar` |
| `proxima` | C | [A] | [] | [] | `Fila vazia.` |
| `salvar` e `carregar` | — | [] | [] | [] | biblioteca A, B, C na ordem; player novo vazio |

### Invariantes
- A biblioteca possui as músicas; o player só as referencia, e toda referência do player aponta para uma música da biblioteca atual.
- Nenhum comando remove música da biblioteca. Só o `carregar` descarta músicas, e antes dele o player que as referenciava já foi destruído.
- Um comando que devolve `MP_ERRO` não altera a biblioteca, o player nem o arquivo existente.
- Fila, histórico, avanço e música atual nunca são persistidos.
- O player é sempre destruído antes da biblioteca.

### Complexidade
| Operação | Tempo | Motivo |
|---|---|---|
| `cadastrar` | O(n) | busca do id repetido; a inserção no fim é O(1) (M08) |
| `listar`, `localizar`, `salvar`, `carregar` | O(n) | um percurso da biblioteca ou do arquivo |
| `selecionar`, `enfileirar` | O(n) | busca do id (`lse_buscar`), mais O(k) do avanço no `selecionar` |
| `proximo` | O(k + 1) | esvazia o avanço se a música mudou (M09) |
| `proxima`, `atual`, `anterior`, `avancar` | O(1) | só mexem no topo ou na frente |

n é o número de músicas e k, o número de entradas do avanço. Os custos assumem textos de tamanho limitado (79 bytes) e alocação em tempo constante.