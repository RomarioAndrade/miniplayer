# Relatório de testes

## M01 — Música
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | dados válidos: `1, "wasurerarenai", "sakanaction", 4` | ponteiro não nulo e campos corretos | ponteiro válido; `id`, `titulo` e `duracao` conferidos pelos `assert` | aprovado |
| T01b | M01 | musica_imprimir | música criada no T01 | mostrar título, artista e duração | `Musica: wasurerarenai - sakanaction , duração: 4` | aprovado |
| T01c | M01 | musica_destruir | música criada no T01 | memória liberada, sem vazamento | AddressSanitizer não acusou nada | aprovado |

### Execução
```
$ make test
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_musica.c src/musica.c -o build/test_musica
== build/test_musica ==
Musica: wasurerarenai - sakanaction , duração: 4
```
Compilou sem nenhum aviso.

### Memória (M01)
Rodamos o mesmo teste com o AddressSanitizer:
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude tests/test_musica.c src/musica.c -o build/test_musica_asan
$ ./build/test_musica_asan
Musica: wasurerarenai - sakanaction , duração: 4
```
Nenhum vazamento nem acesso inválido.

### O que ainda não foi testado
- Falha de `malloc` na `musica_criar`: hoje o código não confere se o `malloc` devolveu `NULL`.
- Título ou artista com mais de 79 caracteres: a `musica_criar` usa `strcpy`, que estoura o vetor de 80 posições nesse caso.
- `musica_imprimir(NULL)`: o código trata (não imprime nada), mas o teste não cobre.
- `musica_destruir(NULL)`: para o programa no `assert`.

## M02 — Lista vazia
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T02 | M02 | lse_criar | criar uma lista nova | ponteiro não nulo | com o stub do kit voltava `NULL` e o teste parava; com a nossa implementação devolve a lista | aprovado |
| T03 | M02 | lse_tamanho | lista recém-criada | 0 | 0 | aprovado |
| T04 | M02 | lse_primeiro | lista vazia | `NULL` | `NULL` | aprovado |
| T05 | M02 | lse_destruir | lista vazia, passando `NULL` como função de destruir carga | lista liberada, sem vazamento | antes vazavam 16 bytes; depois de implementar, nenhum vazamento | aprovado |

### Antes da implementação
Primeiro rodamos o teste da M02 com o stub original do kit, só pra ver ele falhar:
```
m02_kit: missoes/M02/TESTE_INCREMENTAL_M02.c:8: teste_lista_vazia: Assertion `l != NULL && "lse_criar deve retornar uma lista valida"' failed.
Abortado (exit 134)
```
Com a versão que a gente já tinha começado, o teste passava, mas não estava certo de verdade: o gcc dava um aviso na `lse_tamanho` (faltava `return`) porque a `lse_destruir` ainda não liberava nada.

### Depois da implementação
```
$ make -f missoes/M02/Makefile.incremental test_m02
cc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M02/TESTE_INCREMENTAL_M02.c src/lse.c -o build/m02_incremental
./build/m02_incremental
M02: teste de contrato passou.
```

### Memória (M02)
- Pra procurar vazamento usamos o AddressSanitizer, porque o valgrind não está instalado na máquina:
  `cc -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude missoes/M02/TESTE_INCREMENTAL_M02.c src/lse.c`
  Com o código final ele não reclamou de nada.
- Também rodamos o `test_lse.c` antigo (naquele momento ainda com o trecho de inserção comentado) e deu `test_lse: OK`. O `make test` da raiz continuou funcionando.


## M03 — Construção e percurso da lista
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T06 | M03 | lse_tamanho, lse_primeiro, lse_percorrer | lista vazia | tamanho 0, primeiro `NULL`, percurso sem visitas | igual ao esperado | aprovado |
| T07 | M03 | lse_inserir_inicio, lse_percorrer | inserir 1 elemento | tamanho 1, primeiro correto, 1 visita | igual ao esperado | aprovado |
| T08 | M03 | lse_inserir_inicio, lse_percorrer | inserir 3 elementos (a, b, c) | percurso na ordem c, b, a (LIFO na cabeça); nós alcançáveis = tamanho a cada inserção | igual ao esperado | aprovado |
| T09 | M03 | lse_inserir_inicio | cargas de tipos diferentes (`int`, `struct`, string) | lista guarda e devolve os ponteiros sem conhecer o tipo | igual ao esperado | aprovado |
| T10 | M03 | lse_inserir_inicio | carga `NULL` | devolve 1, tamanho 1, callback chamado 1 vez | igual ao esperado | aprovado |
| T11 | M03 | lse_destruir | 3 cargas alocadas no heap, com callback destrutor | callback chamado 3 vezes, sem vazamento | igual ao esperado | aprovado |
| T12 | M03 | lse_inserir_inicio / lse_percorrer / lse_destruir | `lista == NULL` (e `cb_visitar == NULL`) | inserir devolve 0; percorrer e destruir não fazem nada nem quebram | igual ao esperado | aprovado |

### Execução
```
$ make -f missoes/M03/Makefile.incremental test_m03
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M03/test_m03.c src/lse.c -o build/test_m03_incremental
./build/test_m03_incremental
M03: todos os testes passaram.
```

### Memória (M03)
- Compilador: gcc 15.2.0 (Ubuntu, via WSL). Ferramenta: AddressSanitizer e UBSan.
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude missoes/M03/test_m03.c src/lse.c -o build/m03_asan
$ ./build/m03_asan
M03: todos os testes passaram.
```
Nenhum vazamento nem acesso inválido foi reportado.

### Casos-limite cobertos
- Estrutura vazia: T06.
- Estrutura com um elemento: T07.
- Carga `NULL`: T10.
- Entradas `NULL`: T12.
- Falha de alocação: não simulada nesta missão; no código, `lse_inserir_inicio` devolve 0 sem alterar a lista.

### Problemas encontrados
- O enunciado usa `t_visitar` no protótipo e declara `t_lse_visitar`; usamos `t_lse_visitar`.
- A primeira versão rejeitava carga `NULL`, contra o enunciado; corrigido.
- Asteriscos perdidos ao copiar o código causaram erro de sintaxe; corrigido.

## M04 — Inserção no fim, busca e remoção
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T13 | M04 | lse_inserir_fim, lse_buscar | `teste_inserir_fim_e_buscar`: inserir `a`, `b`, `c` em lista vazia; buscar `a` (início), `b` (meio), `c` (fim) e `99` (ausente) | ordem a, b, c; busca devolve a própria carga; `NULL` para ausente; a busca não altera a lista | igual ao esperado | aprovado |
| T14 | M04 | lse_remover | `teste_remover_cabeca_meio_cauda`: lista `a,b,c,d`; remover `b` (meio), `d` (fim) e `a` (início) | devolve a carga removida; cadeia religada; lista final só com `c`, tamanho 1 | antes devolvia `NULL` (stub); depois da implementação, igual ao esperado | aprovado |
| T15 | M04 | lse_remover_inicio | `teste_remover_inicio`: lista vazia, depois lista `a,b,c` | `NULL` na lista vazia; cargas devolvidas na ordem `a`, `b`; tamanho diminui a cada remoção | igual ao esperado | aprovado |
| T16 | M04 | lse_remover | chave repetida: `a` e `b` valem 5; lista `c,a,b` | remove só a primeira ocorrência (`a`); `b` continua na lista | igual ao esperado | aprovado |
| T17 | M04 | lse_remover | chave ausente (99) | devolve `NULL`; lista e tamanho não mudam | igual ao esperado | aprovado |
| T18 | M04 | lse_remover_inicio, lse_inserir_fim | esvaziar a lista com `lse_remover_inicio` e inserir de novo | lista vazia (tamanho 0) devolve `NULL`; depois de reinserir, tamanho 1 e carga correta | igual ao esperado | aprovado |
| T19 | M04 | lse_buscar, lse_remover | `teste_generico_musicas`: registros `musica_t` com `id`, comparador por `id` | acha e remove a música 22 e mantém a 11 | igual ao esperado | aprovado |
| T20 | M04 | todas | `teste_argumentos_invalidos`: lista `NULL`, lista vazia, comparador `NULL` | `lse_inserir_fim(NULL,…) == 0`; `NULL` nas demais; nada quebra; a lista continua íntegra | antes falhava: `lse_inserir_fim(NULL,&x)` devolvia `-1`; depois da correção, igual ao esperado | aprovado |
| T21 | M04 | lse_remover | remover por chave o único elemento da lista | devolve a carga; lista vazia (tamanho 0) | igual ao esperado | aprovado |

### Antes da implementação (19/11)
Com `lse_remover` ainda como stub, o teste da M04 parava na primeira remoção (a regressão da M02 e da M03 passava):
```
$ make test_missoes
./build/m02_incremental
M02: teste de contrato passou.
./build/test_m03_incremental
M03: todos os testes passaram.
./build/test_m04_incremental
test_m04_incremental: missoes/M04/test_m04.c:45: teste_remover_cabeca_meio_cauda: Assertion `lse_remover(l,&b,comparar_int)==&b' failed.
make: *** [missoes/M04/Makefile.incremental:10: test_m04] Abortado
```

### Depois de implementar `lse_remover` (19/11)
Com `lse_remover` pronta, o teste avançou e parou em outro defeito, no `lse_inserir_fim` (devolvia `-1` para lista `NULL`, e o contrato e o teste do professor esperam `0`):
```
$ make -f missoes/M04/Makefile.incremental test_m04
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M04/test_m04.c src/lse.c -o build/test_m04_incremental
./build/test_m04_incremental
test_m04_incremental: missoes/M04/test_m04.c:80: teste_argumentos_invalidos: Assertion `lse_inserir_fim(NULL,&x)==0' failed.
make: *** [missoes/M04/Makefile.incremental:10: test_m04] Abortado
```
Nessa execução, o compilador ainda avisava `unused variable` (`a`, `b`, `c`, `ausente`) nas duas funções de teste que não tinham sido preenchidas. Esses avisos desapareceram quando os testes foram completados.

### Depois das correções e dos testes completos (20/11)
Correções no código: `lse_inserir_fim` passou a devolver `0` para lista `NULL` e a conferir o `malloc` antes de usar o nó; `lse_tamanho(NULL)` passou a devolver `0` (como diz o contrato); o comentário `/* TODO M04` de `lse_remover_inicio` foi fechado (tirava o aviso `-Wcomment`).
```
$ make -f missoes/M04/Makefile.incremental test_m04; echo "codigo: $?"
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M04/test_m04.c src/lse.c -o build/test_m04_incremental
./build/test_m04_incremental
M04: todos os testes passaram.
codigo: 0
```
Compilou sem nenhum aviso.

### Regressão (M02 + M03 + M04)
```
$ make test_missoes; echo "codigo: $?"
./build/m02_incremental
M02: teste de contrato passou.
./build/test_m03_incremental
M03: todos os testes passaram.
./build/test_m04_incremental
M04: todos os testes passaram.
codigo: 0
```
M02 e M03 continuam aprovadas depois da M04, sem regressão.

### Memória (M04)
- Compilador: gcc 15.2.0 (Ubuntu, via WSL). Ferramenta: AddressSanitizer e UBSan.
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude missoes/M04/test_m04.c src/lse.c -o build/test_m04_asan
$ ./build/test_m04_asan; echo "codigo: $?"
M04: todos os testes passaram.
codigo: 0
```
Nenhum vazamento nem acesso inválido foi reportado.
- Regressão da M03 com os mesmos detectores:
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude missoes/M03/test_m03.c src/lse.c -o build/test_m03_asan
$ ./build/test_m03_asan; echo "codigo: $?"
M03: todos os testes passaram.
codigo: 0
```
- Os testes da M04 usam variáveis automáticas como carga e passam `NULL` em `lse_destruir`, então nada é liberado indevidamente. Os nós removidos são liberados por `lse_remover` e `lse_remover_inicio`, e o ASan não acusou vazamento.

### Casos-limite cobertos
- Estrutura vazia: T15, T18 e T20 (busca, remoção e remoção do início em lista vazia).
- Estrutura com um elemento: T13 (primeira inserção), T14 (lista final com um nó) e T21 (remoção por chave do único elemento).
- Remoção no início, no meio e no fim: T14 e T15.
- Chave repetida: T16. Chave ausente: T17.
- Esvaziar e reutilizar a lista: T18.
- Tipo de carga diferente de `int` (registro de música): T19.
- Entradas `NULL` (lista e comparador): T20.

### O que ainda não foi testado
- Falha de `malloc` em `lse_inserir_fim`: não simulada. No código, a função confere o `malloc` e devolve `0` sem alterar a lista.
- Carga `NULL` em busca e remoção: os testes da M04 não usam carga `NULL`, porque o retorno `NULL` fica ambíguo ("não achou" ou "achou carga `NULL`"). A limitação está registrada em `docs/contratos.md`.
- `lse_tamanho(NULL) == 0`: o código já está alinhado com o contrato, mas os testes da M04 não têm uma asserção específica para esse caso.


## M05 — Inserção ordenada
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T22 | M05 | lse_inserir_ordenado | `teste_vazia_inicio_meio_fim`: inserir 20 (lista vazia), 10 (início), 30 (fim), 15 (meio), depois 5 (novo início) e 40 (novo fim) | lista sempre ordenada: 5, 10, 15, 20, 30, 40; `tamanho` correto a cada inserção; ordem conferida ponteiro a ponteiro | o kit trazia `assert(1==0)`; depois do teste completo, igual ao esperado | aprovado |
| T23 | M05 | lse_inserir_ordenado | `teste_duplicados_estaveis`: registros `musica_t` com `id` 10 (primeira), 10 (segunda), 5, 10 (terceira) e 20 | o novo elemento entra depois dos que têm a mesma chave: ordem final 5, primeira, segunda, terceira, 20; `lse_primeiro` devolve o `id` 5 | igual ao esperado | aprovado |
| T24 | M05 | lse_inserir_ordenado | `teste_invalido_e_reinsercao`: lista `NULL`, comparador `NULL` (em lista vazia e não vazia) | devolve `0`; a lista e o `tamanho` não mudam | igual ao esperado | aprovado |
| T25 | M05 | lse_inserir_ordenado | reinserir a mesma carga | cria um novo nó, depois do igual já existente; `tamanho` aumenta 1 | igual ao esperado | aprovado |
| T26 | M05 | lse_inserir_ordenado, lse_remover | remover um elemento com `lse_remover` e inseri-lo de novo | a lista volta à posição ordenada correta | igual ao esperado | aprovado |

### Antes da implementação (teste do kit)
O arquivo `test_m05.c` entregue pelo professor traz três `assert(1==0)` propositais. Rodando-o contra o `lse.c`, ele para no primeiro:
```
$ ./build/test_m05_incremental
test_m05_incremental: missoes/M05/test_m05.c:20: teste_vazia_inicio_meio_fim: Assertion `1==0' failed.
codigo: 134
```
O compilador também avisava `unused variable` (`a`, `b`, `c`, `d`) em `teste_duplicados_estaveis` e `unused function` para `comparar_int` e `comparar_musica`. Esses avisos desapareceram quando os testes foram completados.

### Depois dos testes completos (24/11)
```
$ make test_m05; echo "codigo: $?"
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M05/test_m05.c src/lse.c -o build/test_m05_incremental
./build/test_m05_incremental
M05: todos os testes passaram.
codigo: 0
```
Compilou sem nenhum aviso.

### Regressão (M02 + M03 + M04 + M05)
```
$ make test_missoes; echo "codigo: $?"
./build/m02_incremental
M02: teste de contrato passou.
./build/test_m03_incremental
M03: todos os testes passaram.
./build/test_m04_incremental
M04: todos os testes passaram.
./build/test_m05_incremental
M05: todos os testes passaram.
codigo: 0
```
M02, M03 e M04 continuam aprovadas depois da M05, sem regressão.

### Memória (M05)
- Compilador: gcc 15.2.0 (Ubuntu, via WSL). Ferramenta: AddressSanitizer e UBSan (o ASan inclui o detector de vazamentos, LeakSanitizer).
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined missoes/M05/test_m05.c src/lse.c -o build/test_m05_asan
$ ./build/test_m05_asan; echo "codigo: $?"
M05: todos os testes passaram.
codigo: 0
```
Nenhum vazamento nem acesso inválido foi reportado. O valgrind não está instalado neste ambiente, e a verificação de vazamentos foi feita com o LeakSanitizer.
- Os testes usam variáveis automáticas como carga e passam `NULL` em `lse_destruir`, então nenhuma carga é liberada indevidamente. A lista só aloca e libera os nós.

### Casos-limite cobertos
- Lista vazia: T22 (primeira inserção) e T24 (argumentos inválidos).
- Inserção no início, no meio e no fim: T22.
- Valores iguais (empates estáveis): T23.
- Mesma carga inserida duas vezes: T25.
- Tipo de carga diferente de `int` (registro de música): T23.
- Entradas `NULL` (lista e comparador) sem alterar a lista: T24.
- Integração com a M04 (remover e reinserir): T26.




## M06 — Pilha por composição
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T27 | M06 | todas | `test_m06.c` (kit): LIFO, topo não destrutivo, pilhas independentes, destruição com e sem callback, pilha `NULL` | conforme os contratos do enunciado | igual ao esperado | aprovado |
| T28 | M06 | empilhar, desempilhar, topo | `teste_cenario_enunciado` (próprio): empilhar A, B, C; topo; desempilhar; empilhar D | topo C, sai C, topo D; ordem restante D, B, A; depois `NULL` | igual ao esperado | aprovado |
| T29 | M06 | empilhar, desempilhar, topo | `teste_intercalacao_com_modelo` (próprio): 15 operações intercaladas, conferidas contra um vetor-modelo, com desempilhar em pilha vazia no meio | topo e carga desempilhada iguais ao modelo a cada passo; `NULL` na pilha vazia | igual ao esperado | aprovado |

### Execução e regressão (27/11)
```
$ make test
== build/test_pilha ==
test_pilha: OK
$ make test_missoes
M02: teste de contrato passou.
M03: todos os testes passaram.
M04: todos os testes passaram.
M05: todos os testes passaram.
M06: todos os testes passaram.
```
Compilou sem avisos. Com AddressSanitizer e UBSan (`test_m06.c` e `tests/test_pilha.c`), nenhum vazamento nem acesso inválido.

Para conferir que o teste próprio detecta erro, trocamos `lse_inserir_inicio` por `lse_inserir_fim` numa cópia da pilha: o teste falhou, como esperado.

### Antes da implementação de empilhar e desempilhar
Com `pilha_empilhar` e `pilha_desempilhar` ainda como stubs (devolviam `0` e `NULL`), o teste do kit parava na primeira inserção:
```
$ make test_m06
./build/test_m06_incremental
test_m06_incremental: missoes/M06/test_m06.c:11: lifo: Assertion `pilha_empilhar(p,&a)==1' failed.
codigo: 134
```
Depois de implementar as duas funções, o teste passou.

### Regressão por missão (27/11)
```
$ make test_m02; make test_m03; make test_m04; make test_m05; make test_m06; echo "codigo: $?"
./build/m02_incremental
M02: teste de contrato passou.
./build/test_m03_incremental
M03: todos os testes passaram.
./build/test_m04_incremental
M04: todos os testes passaram.
./build/test_m05_incremental
M05: todos os testes passaram.
./build/test_m06_incremental
M06: todos os testes passaram.
codigo: 0
```
Com o kit da M07 já instalado em `missoes/M07`, `make test_missoes` também tenta montar `test_m07`, que depende do `src/player.c` (ainda inexistente), então termina com erro. Isso não indica regressão: a regressão da M06 foi executada missão por missão, como acima.

### Testes próprios (`make test`)
```
$ make test; echo "codigo: $?"
== build/test_musica ==
Musica: wasurerarenai - sakanaction , duração: 4
== build/test_pilha ==
test_pilha: OK
codigo: 0
```
O aviso `unused parameter` em `src/musica.c` (função `musica_t`) é anterior à M06 e continua pendente, sem relação com a pilha.

### Memória (M06)
- Compilador: gcc 15.2.0 (Ubuntu, via WSL). Ferramenta: AddressSanitizer e UBSan (o ASan inclui o detector de vazamentos, LeakSanitizer).
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined missoes/M06/test_m06.c src/pilha.c src/lse.c -o build/test_m06_asan
$ ./build/test_m06_asan; echo "codigo: $?"
M06: todos os testes passaram.
codigo: 0
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined tests/test_pilha.c src/pilha.c src/lse.c -o build/test_pilha_asan
$ ./build/test_pilha_asan; echo "codigo: $?"
test_pilha: OK
codigo: 0
```
Nenhum vazamento nem acesso inválido foi reportado. O valgrind não está instalado neste ambiente.
- No teste `propriedade`, as cargas são alocadas com `malloc` e a pilha as libera com o callback `liberar`. Nos demais testes, as cargas são variáveis automáticas e a pilha é destruída com callback `NULL`, então nada é liberado indevidamente.

### Casos-limite cobertos
- Pilha vazia: `pilha_topo` e `pilha_desempilhar` devolvem `NULL` (T27, T28 e T29, inclusive no meio da sequência).
- Pilha com um elemento: ao desempilhar o último, a pilha volta a ficar vazia e continua utilizável (T27, T28).
- Reutilização depois de esvaziar: empilhar de novo e consultar o topo (T27, T29).
- Topo não destrutivo: consultas repetidas devolvem a mesma carga (T27, T28).
- Pilhas independentes: duas instâncias não interferem entre si (T27).
- Destruição com callback (cargas liberadas) e com `NULL` (cargas intactas), e pilha vazia com callback sem chamá-lo (T27).
- Pilha `NULL`: `pilha_empilhar` devolve `0`; `pilha_topo` e `pilha_desempilhar` devolvem `NULL`; `pilha_destruir(NULL, ...)` não faz nada (T27).
- Intercalação longa de operações conferida contra um modelo (T29).

### O que ainda não foi testado
- Falha de `malloc` em `pilha_criar` e em `pilha_empilhar`: não simulada. No código, se a alocação da pilha falha depois da criação da lista, a lista é liberada com `lse_destruir(lista, NULL)`; e em `lse_inserir_inicio` o `malloc` é conferido antes de alterar a lista.
- Carga `NULL`: não testada, de propósito. O enunciado pede cargas não nulas, porque `NULL` seria ambíguo com o retorno de pilha vazia.
- Pilhas com milhares de elementos (desempenho): não medido; a análise de O(1) vem do código das operações da lista.

### Problemas encontrados
- A primeira versão de `pilha.c` redeclarava `t_elem` e montava um encadeamento próprio; foi substituída pela composição com `t_lse *lista`, como pede o enunciado.
- Faltava `#include <stdlib.h>`, e a compilação falhava com `implicit declaration of function 'malloc'`.
- Na falha parcial de `pilha_criar`, o código fazia `free` de um ponteiro `NULL` e a lista criada antes vazava; passou a usar `lse_destruir(lista, NULL)`.
- `pilha_topo` devolvia o ponteiro da lista em vez da carga; passou a usar `lse_primeiro(p->lista)`.

## M07 — Histórico e navegação (player)
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T30 | M07 | todas | `test_m07.c` (kit): `navegacao` (exemplo do enunciado com ramificação, limites do histórico e do avanço, reproduzir a mesma música), `independentes` (dois players) e `invalidos` (controlador `NULL`, música `NULL`) | conforme os contratos do enunciado; músicas não são liberadas pelo player | antes falhava na compilação (sem `src/player.c`); depois, igual ao esperado | aprovado |
| T31 | M07 | player_criar, player_destruir | `falha_ao_criar` (`tests/test_player_falha.c`): falha na 1ª e na 2ª pilha de `player_criar`, e criação e destruição normais | devolve `NULL` e nada fica alocado (criadas = destruídas); em sucesso, as duas pilhas são destruídas | igual ao esperado | aprovado |
| T32 | M07 | player_reproduzir | `falha_ao_reproduzir`: `pilha_empilhar` falha ao reproduzir uma música nova | devolve `0`; a música atual e o avanço continuam intactos | igual ao esperado | aprovado |
| T33 | M07 | player_anterior, player_avancar | `falha_ao_navegar`: `pilha_empilhar` falha em `anterior` e em `avançar` | devolve `0`; o estado continua intacto e a navegação funciona depois | igual ao esperado | aprovado |

### Antes da implementação
Com o kit instalado e sem `src/player.c`, o teste da M07 não compilava (o enunciado avisa que isso é esperado):
```
$ make test_m07
make: *** No rule to make target 'src/player.c', needed by 'build/test_m07_incremental'.  Stop.
```
Também por isso `make test_missoes` terminava com erro nesse período; a regressão foi executada missão por missão.

### Depois da implementação (30/11)
```
$ make test_m07
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M07/test_m07.c src/player.c src/pilha.c src/lse.c  -o build/test_m07_incremental
./build/test_m07_incremental
M07: todos os testes passaram.
```
Compilou sem avisos. As opções do `gcc` aparecem repetidas porque o `Makefile.incremental` do professor soma as flags dele às do Makefile principal; não afeta o resultado.

### Regressão (M02 a M07)
```
$ make test_m02; make test_m03; make test_m04; make test_m05; make test_m06; make test_m07; echo "codigo: $?"
./build/m02_incremental
M02: teste de contrato passou.
./build/test_m03_incremental
M03: todos os testes passaram.
./build/test_m04_incremental
M04: todos os testes passaram.
./build/test_m05_incremental
M05: todos os testes passaram.
./build/test_m06_incremental
M06: todos os testes passaram.
./build/test_m07_incremental
M07: todos os testes passaram.
codigo: 0
$ make test_missoes; echo "codigo: $?"
(...) M02 a M07 passam
codigo: 0
```
Com o `src/player.c` pronto, `make test_missoes` voltou a terminar sem erro. As missões anteriores continuam aprovadas, sem regressão.

### Teste próprio de falhas de alocação
O kit não simula falhas de alocação, então `tests/test_player_falha.c` troca a pilha real por uma pilha falsa (vetor simples) com falhas programáveis e é compilado só com `src/player.c`:
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_player_falha.c src/player.c -o build/test_player_falha
$ ./build/test_player_falha; echo "codigo: $?"
test_player_falha: OK
codigo: 0
```

### Memória (M07)
- Compilador: gcc 15.2.0 (Ubuntu, via WSL). Ferramenta: AddressSanitizer e UBSan (o ASan inclui o detector de vazamentos, LeakSanitizer).
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined missoes/M07/test_m07.c src/player.c src/pilha.c src/lse.c -o build/test_m07_asan
$ ./build/test_m07_asan; echo "codigo: $?"
M07: todos os testes passaram.
codigo: 0
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined tests/test_player_falha.c src/player.c -o build/test_player_falha_asan
$ ./build/test_player_falha_asan; echo "codigo: $?"
test_player_falha: OK
codigo: 0
```
Nenhum vazamento nem acesso inválido foi reportado. O valgrind não está instalado neste ambiente.
- O player nunca libera músicas: nos testes as músicas são variáveis automáticas, e `player_destruir` usa o callback `NULL` nas duas pilhas. O teste `navegacao` confere que os campos das músicas continuam intactos depois de destruir o player.

### Casos-limite cobertos
- Histórico e avanço vazios: `anterior` e `avançar` devolvem `0` sem alterar nada (T30).
- Primeira reprodução: não empilha `NULL`, e `anterior` logo depois devolve `0` (T30).
- Reproduzir a mesma música que já é a atual: sucesso sem alteração, preservando o avanço (T30).
- Ramificação: reproduzir uma música nova esvazia o avanço (T30).
- Dois players independentes (T30).
- Controlador `NULL` e música `NULL`: `0` ou `NULL`, sem alterar o estado (T30).
- Falhas de alocação na criação, em `reproduzir`, em `anterior` e em `avançar` (T31 a T33).

### O que ainda não foi testado
- Falha do primeiro `malloc` de `player_criar` (o do próprio `t_player`): não simulada, pois exigiria substituir o `malloc`. No código, a função devolve `NULL` antes de qualquer outra alocação.
- Exclusão segura de uma música referenciada pelo player: não existe ainda; fica para uma missão posterior (ver contratos).
- Históricos muito longos (desempenho): não medido; a análise de O(1) e O(k) vem do código.

### Problemas encontrados
- Antes de existir `src/player.c`, `make test_missoes` terminava com erro; era esperado e foi resolvido com a implementação do módulo.
- As opções de compilação do `Makefile.incremental` do professor aparecem duplicadas na linha do `gcc`; não afeta o resultado e o arquivo não foi alterado.

## M08 — Fila (FIFO) e otimização da LSE (ponteiro `fim`)
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T34 | M08 | fila_criar, fila_enfileirar, fila_desenfileirar, fila_frente | `fifo` (`test_m08.c`): ordem de saída igual à de entrada; `fila_frente` não remove | FIFO preservada; a frente é devolvida sem remover | antes (com `fila_frente` e `fila_destruir` ainda stubs): o teste abortava em `test_m08.c:26`; depois, igual ao esperado | aprovado |
| T35 | M08 | fila_desenfileirar, fila_destruir | `propriedade`: a fila não libera as cargas ao desenfileirar; ao destruir, o callback libera as restantes | a fila é dona só dos nós; as cargas restantes são liberadas pelo callback | antes: não chegava a rodar (o teste abortava em `test_m08.c:26`); depois, igual ao esperado | aprovado |
| T36 | M08 | lse_* (com `fim`) | `lista_mista`: sequência mista de inserções e remoções na LSE | a lista continua consistente (`inicio`, `fim` e `tamanho`) | antes: não chegava a rodar; depois, igual ao esperado | aprovado |
| T37 | M08 | lse_inserir_fim (otimização) | `test_m08` com a LSE **sem** `fim` (commit `20f5a66`, 24/11) e com a LSE **com** `fim` (atual) | passa nas duas versões; só o custo do `enfileirar` muda | LSE sem `fim`: aprovado; LSE com `fim`: aprovado | aprovado |
| T38 | M02 a M07 | regressão com a LSE nova | `make test_missoes` | as missões anteriores continuam passando | M02 a M08 passaram | aprovado |
| T39 | M08 | fila e LSE | `test_m08` com AddressSanitizer e UBSan | sem erros de memória nem comportamento indefinido | `codigo: 0`, sem mensagens do ASan | aprovado |

### Antes da implementação
Com o kit da M08 instalado, `fila_criar`, `fila_enfileirar` e `fila_desenfileirar` já estavam feitas pelo Romário, mas `fila_frente` e `fila_destruir` ainda eram stubs (devolviam `NULL` e não faziam nada). Nesse estado o `make test_m08` compilava, mas abortava na asserção `fila_frente(f) == &a`, em `test_m08.c:26`. Por isso nenhum dos três testes (`fifo`, `propriedade`, `lista_mista`) chegava ao fim.

### Depois da implementação (01/12)
`fila_frente` e `fila_destruir` foram implementadas só com a interface pública da LSE (`lse_primeiro` e `lse_destruir`).
```
$ make test_m08; echo "codigo: $?"
(...)
./build/test_m08_incremental
M08: testes aprovados
codigo: 0
```

### Otimização da LSE: antes e depois
O ponteiro `fim` entrou na `src/lse.c` no commit `0d6542c` (30/11), antes de o `test_m08` poder passar (a fila ainda estava incompleta). Por isso o "antes" foi **reconstruído pelo Git**: a LSE do commit `20f5a66` (24/11) é a última sem `fim`, e nenhum commit mexeu na `lse.c` entre os dois. O arquivo antigo foi gravado só em `build/`, sem alterar nada do projeto.
```
$ git show 20f5a66:src/lse.c > build/lse_antes.c
$ grep -c "l->fim" build/lse_antes.c
0
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M08/test_m08.c src/fila.c build/lse_antes.c -o build/test_m08_antes && ./build/test_m08_antes; echo "codigo: $?"
M08: testes aprovados
codigo: 0
```
A fila funciona sobre a LSE sem `fim`, mas o `lse_inserir_fim` antigo percorre a lista inteira para achar o último nó:
```
t_elem *atual = l->inicio;
while (atual->prox != NULL)
{
    atual = atual->prox;
}
atual->prox = novo;
```
Esse laço roda n-1 vezes numa lista de n elementos, então `fila_enfileirar` custava **O(n)**. Com a LSE atual (`fim` mantido), o mesmo `test_m08` também passa (seção anterior), e a complexidade cai para **O(1)**.

### Justificativa por inspeção: a inserção no fim não percorre a lista
No `lse_inserir_fim` atual (`src/lse.c`, linhas 100 a 124) **não existe laço** (`while`/`for`) nem chamada a função que percorra a lista. Ele faz um número fixo de operações, qualquer que seja o tamanho da lista: uma alocação (`malloc`), a ligação `l->fim->prox = novo` (linha 122), ou `l->inicio = novo` se a lista estava vazia, e a atualização `l->fim = novo` (linha 124). O custo não depende de `tamanho`, portanto `lse_inserir_fim` e `fila_enfileirar` são **O(1)**. `fila_desenfileirar` e `fila_frente` já eram O(1), pois usam o início da lista. Não foi feita medição de tempo; a conclusão vem da inspeção do código.

### Atualização do `fim` em cada operação
Invariantes (comentário da `struct lse`, linhas 20 a 22): lista vazia tem `inicio == NULL`, `fim == NULL` e `tamanho == 0`; lista não vazia tem `fim` alcançável a partir de `inicio` com `fim->prox == NULL`; com um único nó, `inicio == fim`.

| Operação | Efeito sobre `fim` (linha em `src/lse.c`) | `tamanho` |
|---|---|---|
| `lse_criar` | `fim = NULL` junto com `inicio = NULL` (l. 37) | 0 |
| `lse_inserir_inicio` | se a lista estava vazia, `fim = novo` (l. 76 e 78); senão o último continua o mesmo | +1 |
| `lse_inserir_fim` | `fim->prox = novo` (l. 122) ou `inicio = novo` se vazia; depois `fim = novo` (l. 124) | +1 |
| `lse_remover_inicio` | se removeu o único nó, `fim = NULL` (l. 141); senão `fim` não muda | -1 |
| `lse_remover` (por chave) | se o removido é o último (`atual == l->fim`), `fim = anterior`, que é `NULL` se era o único (l. 199 e 201); senão `fim` não muda | -1 |
| `lse_inserir_ordenado` | se inseriu no final (lista vazia, maior valor ou empate no fim), `fim = novo` (l. 253); inserção no início ou no meio não muda `fim` | +1 |
| `lse_destruir` | libera todos os nós e a lista; o `fim` deixa de existir junto com a lista | — |
| `lse_buscar`, `lse_percorrer`, `lse_primeiro`, `lse_tamanho` | só leitura; não alteram `fim` | — |

### Regressão (M02 a M08)
```
$ make test_missoes; echo "codigo: $?"
(...) M02 a M08 passam
./build/test_m08_incremental
M08: testes aprovados
codigo: 0
```
Com a LSE nova (com `fim`), as missões anteriores continuam aprovadas, sem regressão.

### Memória (M08)
- Compilador: gcc 15.2.0 (Ubuntu, via WSL). Ferramenta: AddressSanitizer e UBSan (o ASan inclui o detector de vazamentos, LeakSanitizer).
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined missoes/M08/test_m08.c src/fila.c src/lse.c -o build/test_m08_asan
$ ./build/test_m08_asan; echo "codigo: $?"
M08: testes aprovados
codigo: 0
```
Nenhum vazamento nem acesso inválido foi reportado. O valgrind não está instalado neste ambiente.
- A fila nunca libera cargas ao desenfileirar: só `fila_destruir`, com callback, libera as cargas restantes (T35).

### Casos-limite cobertos
- Ordem FIFO e `fila_frente` sem remover (T34).
- Cargas não liberadas ao desenfileirar; callback libera as restantes ao destruir (T35).
- Sequência mista de inserções e remoções mantendo `inicio`, `fim` e `tamanho` (T36).
- Fila `NULL`: `fila_frente` e `fila_desenfileirar` devolvem `NULL`; `fila_destruir(NULL, ...)` não faz nada (por inspeção do código).
- Fila vazia: `fila_frente` e `fila_desenfileirar` devolvem `NULL` (por inspeção do código).
- Fila com um único elemento: `inicio == fim`; ao desenfileirar, `fim` volta a `NULL` (por inspeção do código).

### O que ainda não foi testado
- Falha de `malloc` em `fila_criar` e em `lse_inserir_fim`: não há teste de injeção de falha para a fila; o tratamento (liberar a alocação parcial e devolver `NULL`/`0`) foi conferido só por inspeção.
- Tempo de execução: a complexidade O(1) vem da inspeção do código, sem benchmark.
- Integração da fila com o player: fica para a M09.

### Problemas encontrados
- A otimização do `fim` foi feita antes de o `test_m08` poder passar, o que impediu o registro "antes" na hora; foi reconstruído pelo Git (seção acima), sem alterar nenhum arquivo do projeto.
- Uma busca no Git pelo texto `t_elem *fim` apontou um commit antigo da M02 (texto parecido); foi descartada, e o commit certo foi identificado pelo acesso ao campo `l->fim` (`0d6542c`).

## M09 — Fila de reprodução no player
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T40 | M09 | player_enfileirar, player_proxima | fila vazia, `NULL`, duplicatas (A, A, B); consultar duas vezes | rejeita `NULL`; aceita duplicatas; `proxima` devolve a frente sem retirar; `atual` não muda | igual ao esperado (teste temporário, ver abaixo) | aprovado |
| T41 | M09 | player_reproduzir, player_anterior, player_avancar | seleção direta e navegação com a fila cheia | nenhuma delas consome a fila | igual ao esperado (teste temporário) | aprovado |
| T42 | M09 | player_criar, player_destruir | criar e destruir o player com a fila ainda cheia, com ASan | nenhum vazamento; músicas intactas | ASan sem mensagens (teste temporário) | aprovado |
| T43 | M09 | player_criar (falha) | `test_player_falha`: as duas pilhas são criadas e `fila_criar` falha | devolve `NULL` e libera as duas pilhas | igual ao esperado, com o `player_proximo` real (também com ASan) | aprovado |
| T44 | M09 | player_enfileirar (falha) | `test_player_falha`: `fila_enfileirar` falha | devolve `0`; fila, atual e pilhas intactas | igual ao esperado, com o `player_proximo` real (também com ASan) | aprovado |
| T45 | M09 | player_proximo (falha) | `test_player_falha`: empilhar a atual no histórico falha | devolve `0`; a música continua na frente da fila | igual ao esperado, com o `player_proximo` real (também com ASan) | aprovado |
| T46 | M09 | integração e limites | `make test_m09` (`integracao` e `limites`) | `M09: testes aprovados.` | antes: não compilava (stub de `player_proximo`); depois: `M09: testes aprovados.`, código 0 (também com ASan) | aprovado |
| T47 | M02 a M09 | regressão | `make test_missoes` | as missões anteriores continuam passando | M02 a M09 passam (código 0) | aprovado |
| T48 | M09 | demonstração com biblioteca | `tests/demo_m09.c`: biblioteca (LSE) com 3 músicas, roteiro do enunciado e destruição | retornos 1, 1, 1, 1, 1, 1, 0; avançar não consome a fila; a biblioteca libera as músicas uma única vez | igual ao esperado; com ASan e UBSan, sem mensagens (código 0) | aprovado |

### Antes da implementação
Com o kit da M09 instalado (commit `593dd70`) e só as declarações em `include/player.h`, `make test_m09` não compilava. O stub de `player_proximo` passava o player para `fila_frente`:
```
$ make test_m09
src/player.c:164:24: error: passing argument 1 of ‘fila_frente’ from incompatible pointer type [-Wincompatible-pointer-types]
src/player.c:164:12: error: returning ‘void *’ from a function with return type ‘int’ makes integer from pointer without a cast [-Wint-conversion]
```

### Partes do Romário (03/12)
Implementados: o campo `reproducao`, `player_criar` (liberando as duas pilhas se a fila falhar), `player_destruir` (destruindo também a fila), `player_enfileirar` e `player_proxima`. Problemas corrigidos durante a implementação:
- `player_proxima` usava `fila_desenfileirar`, que **retirava** a música. Passou a usar `fila_frente`, que só consulta.
- Na falha de `fila_criar`, o código chamava `fila_destruir` na fila que não existia (`NULL`) e deixava as duas pilhas sem liberar. Passou a destruir as duas pilhas.

Enquanto `player_proximo` não compila, as funções acima foram conferidas com uma **cópia temporária** de `src/player.c` (fora do projeto) em que `player_proximo` devolve `0`. Um teste temporário cobriu T40 a T42 com AddressSanitizer e UBSan:
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined teste_romario.c player_stub.c src/pilha.c src/fila.c src/lse.c -o teste_romario
$ ./teste_romario; echo "codigo: $?"
partes do Romario: OK
codigo: 0
```

### Teste próprio de falhas de alocação (ampliado)
`tests/test_player_falha.c` ganhou uma **fila falsa** (vetor simples), ao lado da pilha falsa da M07, com falhas programáveis em `fila_criar` e `fila_enfileirar`. Continua sendo compilado só com `src/player.c`. Casos novos:
- `falha_ao_criar`: as duas pilhas são criadas e a fila falha. Confere que `player_criar` devolve `NULL` e que as duas pilhas foram destruídas (`criadas == destruidas == 2`). No caminho sem falha, confere que a fila também é destruída.
- `falha_ao_enfileirar`: o enfileirar falha, a música não entra e o estado não muda.
- `falha_ao_proximo`: o empilhar no histórico falha durante `player_proximo`. Confere que a atual continua a mesma, que a frente da fila continua a mesma e que o histórico continua vazio.

Os dois últimos casos usam `player_proximo`, que é a parte do João. Para validar o próprio teste, ele foi rodado com uma versão de referência de `player_proximo` (consultar → reproduzir → desenfileirar), também numa cópia temporária, e passou. O mesmo aconteceu com o `test_m09` e o `test_m07`:
```
$ ./falha_ref; echo "codigo: $?"
test_player_falha: OK
codigo: 0
$ ./m09_ref; echo "codigo: $?"
M09: testes aprovados.
codigo: 0
```
Esses resultados valem para a versão de referência. Com o `player_proximo` real (João, 04/12), os mesmos testes passam (ver "Depois da implementação").

### Problema encontrado: a M07 deixou de linkar
Como `src/player.c` passou a usar a fila, o alvo do kit da M07 (`missoes/M07/Makefile.incremental`), que compila `player.c` só com `pilha.c` e `lse.c`, passaria a falhar com `undefined reference to fila_frente`. Para não alterar o arquivo do kit, o Makefile principal acrescenta `src/fila.c` aos pré-requisitos de `build/test_m07_incremental`. A receita do kit usa `$(filter %.c,$^)`, e `$^` reúne os pré-requisitos de todas as regras do alvo:
```
$ make -n -B build/test_m07_incremental
gcc (...) missoes/M07/test_m07.c src/player.c src/pilha.c src/lse.c src/fila.c -o build/test_m07_incremental
```

### Depois da implementação
Com o `player_proximo` implementado (João, 04/12), o teste do kit, a regressão e o teste próprio passaram:
```
$ make test_m09; echo "codigo: $?"
(...)
./build/test_m09_incremental
M09: testes aprovados.
codigo: 0
$ make test_missoes; echo "codigo: $?"
(...) M02 a M09 passam
./build/test_m09_incremental
M09: testes aprovados.
codigo: 0
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_player_falha.c src/player.c -o build/test_player_falha && ./build/test_player_falha; echo "codigo: $?"
test_player_falha: OK
codigo: 0
```
Compilou sem avisos. Na regressão, o teste da M07 também passa (`M07: todos os testes passaram.`), porque o Makefile principal acrescenta `src/fila.c` ao seu alvo, como descrito acima.

### Memória (M09)
- Compiladores: gcc 14.2.0 (Debian, Romário) e gcc 15.2.0 (Ubuntu, via WSL, João). Ferramenta: AddressSanitizer e UBSan (o ASan inclui o LeakSanitizer).
- Nos testes temporários, criar e destruir o player com a fila cheia não gerou vazamento nem acesso inválido. As músicas continuaram intactas depois de `player_destruir` (`a.id == 1`, etc.).
- Com o `player_proximo` real, `test_m09` e `test_player_falha` passam com `-fsanitize=address,undefined`, sem nenhum erro de memória (no ambiente do João: gcc 15.2.0, Ubuntu, via WSL); comandos abaixo.

```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined missoes/M09/test_m09.c src/player.c src/pilha.c src/fila.c src/lse.c -o build/test_m09_asan
$ ./build/test_m09_asan; echo "codigo: $?"
M09: testes aprovados.
codigo: 0
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined tests/test_player_falha.c src/player.c -o build/test_player_falha_asan
$ ./build/test_player_falha_asan; echo "codigo: $?"
test_player_falha: OK
codigo: 0
```
Nenhum vazamento nem acesso inválido foi reportado. O valgrind não está instalado neste ambiente.

### Demonstração com biblioteca
`tests/demo_m09.c` mostra a integração com uma biblioteca de verdade: uma LSE que **possui** as músicas (criadas com `musica_criar`), um player que guarda só referências a elas e o roteiro do enunciado. No fim, `player_destruir` libera as estruturas do player e `lse_destruir(biblioteca, musica_destruir)` libera as músicas uma única vez.
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/demo_m09.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c -o build/demo_m09 && ./build/demo_m09; echo "codigo: $?"
```
| Ação | Retorno | Atual | Próxima da fila |
|---|---|---|---|
| reproduzir A | 1 | A | (vazia) |
| enfileirar B | 1 | A | B |
| enfileirar C | 1 | A | B |
| próximo | 1 | B | C |
| anterior | 1 | A | C |
| próximo | 1 | C | (vazia) |
| avançar | 0 | C | (vazia) |

A última linha confirma que avançar no histórico não consome a fila. O programa termina com `Fim: player e biblioteca destruidos.` e `codigo: 0`. Com `-fsanitize=address,undefined` a saída é a mesma, sem mensagens do ASan e com `codigo: 0` (T48). Ao compilar junto com `src/musica.c`, o `-Wextra` mostra dois avisos `unused parameter` em `musica_t`, uma função não usada anterior à M09; não afetam o resultado.

### Casos-limite cobertos
- Player `NULL` em `player_enfileirar` e `player_proxima`; música `NULL` em `player_enfileirar` (T40).
- Fila vazia: `player_proxima` devolve `NULL` (T40).
- Duplicatas na fila (T40).
- Fila cheia na destruição, sem liberar músicas (T42).
- Falhas de alocação em `fila_criar`, `fila_enfileirar` e na reprodução de `player_proximo` (T43 a T45, simuladas).
- `player_proximo` com fila vazia e com player `NULL`: devolve `0` sem alterar nada (T46).
- Música da frente igual à atual: `player_proximo` só consome a entrada, sem mexer no histórico nem no avanço (T46, caso `limites`).
- Falha na reprodução dentro de `player_proximo`: a música continua na frente da fila (T45).
- `avançar` com o avanço vazio falha, e avançar no histórico não consome a fila (T46, T48).

### O que ainda não foi testado
- Falha do `malloc` do próprio `t_player`: não é simulada; no código, devolve `NULL` antes de qualquer outra alocação.
- Exclusão segura de músicas referenciadas pelo player e persistência em arquivos: fora do escopo da M09.

### Problemas encontrados
- O stub de `player_proximo` passava o player no lugar da fila para `fila_frente` (tipos incompatíveis) e não compilava direito. Corrigido com a implementação real: consultar a frente, reproduzir e só então desenfileirar.
- O `src/player.c` passou a depender de `src/fila.c`, o que quebraria o link do teste da M07; foi resolvido no Makefile principal, sem alterar o kit (ver "Problema encontrado: a M07 deixou de linkar").
- Ao compilar a demonstração com `src/musica.c`, o `-Wextra` mostra dois avisos `unused parameter` em `musica_t` (função não usada, anterior à M09). Não afetam o resultado, e por enquanto o arquivo não foi alterado.

## M10 — Persistência da biblioteca
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T49 | M10 | biblioteca_salvar | `test_salvar`: lista vazia sobre arquivo com conteúdo; 4 músicas com duplicata, id negativo e duração 0; sobrescrita de arquivo existente | arquivo de zero bytes; uma linha `id;título;artista;duração` por música, na ordem, com LF; conteúdo antigo substituído; lista inalterada (4 músicas) | igual ao esperado (também com ASan e UBSan) | aprovado |
| T50 | M10 | biblioteca_salvar (registro inválido) | `test_salvar`: título `A;B`, título vazio, título com LF, título com CR, artista vazio, duração -1 e título de 80 bytes sem `'\0'`, sobre um arquivo com `preservar` | devolve `0` e o arquivo existente continua intacto (valida antes de abrir com `"w"`) | igual ao esperado em todos os 7 casos (também com ASan) | aprovado |
| T51 | M10 | biblioteca_salvar (limites) | `test_salvar`: título de 79 bytes; lista `NULL`, caminho `NULL`, caminho vazio e pasta inexistente | 79 bytes é aceito (arquivo de 86 bytes); os quatro casos de argumento inválido devolvem `0` | igual ao esperado | aprovado |
| T52 | M10 | biblioteca_carregar (arquivos válidos) | `test_carregar`: arquivo vazio; LF; CRLF e última linha sem quebra; `INT_MIN`, `INT_MAX`, id negativo e sinal `+`; campos de 79 bytes; ida e volta (salvar e carregar) | lista com as músicas esperadas, na mesma ordem, com duplicatas e campos iguais | igual ao esperado (também com ASan e UBSan) | aprovado |
| T53 | M10 | biblioteca_carregar (arquivos inválidos) | `test_carregar`: 27 linhas inválidas (vazia, campos ausentes ou extras, espaços, sinais, hexadecimal, `1.5`, duração negativa, fora do intervalo de `int`, estouro de `long`, CR no meio, 2ª linha inválida), título de 80 bytes, linha de 300 bytes, NUL embutido, argumentos `NULL` e vazio, pasta inexistente, diretório e arquivo inexistente | devolve `NULL` em todos, sem vazamento (a lista parcial é destruída) | igual ao esperado (também com ASan e UBSan) | aprovado |
| T54 | M10 | kit do professor | `make test_m10` | `M10: testes passaram` | antes: falhava em `test_m10.c:26` (o `carregar` ainda era stub); depois: `M10: testes passaram`, código 0 (também com ASan) | aprovado |
| T55 | M02 a M10 | regressão | `make test_missoes` | as missões anteriores continuam passando | M02 a M10 passam (código 0) | aprovado |
| T56 | M10 | demonstração em duas execuções | `tests/demo_m10.c`: `salvar` numa execução e `carregar` em outra, com troca de biblioteca | salva 3 músicas; a troca com arquivo inexistente devolve `0` e preserva a antiga; a troca com o arquivo salvo devolve `1` e carrega as 3 músicas; player novo sem música atual | igual ao esperado; com ASan e UBSan, sem mensagens (código 0) | aprovado |

### Antes da implementação do carregar
Com o `biblioteca_salvar` implementado e o `biblioteca_carregar` ainda como stub (devolvia `NULL`), o teste do kit falhava onde se esperava:
```
$ make test_m10; echo "codigo: $?"
(...)
./build/test_m10_incremental
test_m10_incremental: missoes/M10/test_m10.c:26: main: Assertion `r && lse_tamanho(r)==0' failed.
make: *** [missoes/M10/Makefile.incremental:8: test_m10] Aborted
codigo: 2
```
A linha 26 é a que carrega o arquivo vazio salvo. Enquanto isso, o `salvar` foi validado pelo teste próprio, que não depende do `carregar`.

### Teste próprio do salvar
`tests/test_salvar.c` confere o **conteúdo exato** do arquivo, lido de volta com `fopen`/`fread`, sem usar o `carregar`. Casos: `biblioteca_vazia`, `ordem_formato_e_duplicatas`, `sobrescreve_arquivo_existente`, `registro_invalido_preserva_arquivo`, `limite_de_79_bytes` e `argumentos_invalidos`.
```
$ mkdir -p build
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_salvar.c src/persistencia.c src/lse.c src/musica.c -o build/test_salvar && ./build/test_salvar; echo "codigo: $?"
test_salvar: OK
codigo: 0
```

### Teste próprio do carregar
`tests/test_carregar.c` (Romário) cobre arquivos válidos e inválidos, entre eles o limite de 79 e de 80 bytes, a linha longa, o NUL embutido, o diretório no lugar do arquivo e a ida e volta com o `salvar`.
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_carregar.c src/persistencia.c src/lse.c src/musica.c -o build/test_carregar && ./build/test_carregar; echo "codigo: $?"
test_carregar: OK
codigo: 0
```

### Depois da implementação
Com o `carregar` implementado, o teste do kit e a regressão passaram:
```
$ make test_m10; echo "codigo: $?"
(...)
./build/test_m10_incremental
M10: testes passaram
codigo: 0
$ make test_missoes; echo "codigo: $?"
(...) M02 a M10 passam
./build/test_m10_incremental
M10: testes passaram
codigo: 0
```
Os únicos avisos de compilação são os dois `unused parameter` em `musica_t` (`src/musica.c`, uma função sem uso, anterior à M09). `src/persistencia.c` compila sem avisos.

### Memória (M10)
- Compilador: gcc 15.2.0 (Ubuntu, via WSL, ambiente do João). Ferramenta: AddressSanitizer e UBSan (o ASan inclui o LeakSanitizer).
- Os quatro programas abaixo passam com `-fsanitize=address,undefined`, sem nenhum erro de memória e sem vazamento (o valgrind não está instalado neste ambiente). O `test_carregar` exercita os caminhos de erro, que destroem a lista parcial.
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined missoes/M10/test_m10.c src/persistencia.c src/lse.c src/musica.c -o build/test_m10_asan && ./build/test_m10_asan; echo "codigo: $?"
M10: testes passaram
codigo: 0
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined tests/test_carregar.c src/persistencia.c src/lse.c src/musica.c -o build/test_carregar_asan && ./build/test_carregar_asan; echo "codigo: $?"
test_carregar: OK
codigo: 0
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined tests/test_salvar.c src/persistencia.c src/lse.c src/musica.c -o build/test_salvar_asan && ./build/test_salvar_asan; echo "codigo: $?"
test_salvar: OK
codigo: 0
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined tests/demo_m10.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c src/persistencia.c -o build/demo_m10_asan && ./build/demo_m10_asan salvar > /dev/null; ./build/demo_m10_asan carregar > /dev/null; echo "codigo: $?"
codigo: 0
```

### Demonstração em duas execuções
`tests/demo_m10.c` mostra a persistência com uma biblioteca de verdade (uma LSE que possui as músicas) e um player que guarda só referências. O programa recebe `salvar` ou `carregar`, e cada modo é uma execução separada.
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/demo_m10.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c src/persistencia.c -o build/demo_m10
$ ./build/demo_m10 salvar; echo "codigo: $?"
$ cat build/biblioteca_demo.txt
$ ./build/demo_m10 carregar; echo "codigo: $?"
```
| Execução | Ação | Retorno | Resultado |
|---|---|---|---|
| 1 (`salvar`) | `biblioteca_salvar` de 3 músicas | 1 | arquivo com 3 linhas; player e biblioteca destruídos (o player primeiro) |
| 2 (`carregar`) | trocar com arquivo inexistente | 0 | a biblioteca antiga (1 música) e o player foram preservados |
| 2 (`carregar`) | trocar com o arquivo salvo | 1 | 3 músicas carregadas, na mesma ordem; player novo sem música atual |
| 2 (`carregar`) | salvar ao sair | 1 | player destruído antes da biblioteca; `codigo: 0` |

O conteúdo do arquivo é `1;Aquarela;Toquinho;240`, `2;Asa Branca;Luiz Gonzaga;180` e `3;Garota de Ipanema;Tom Jobim;200`, uma música por linha. Com `-fsanitize=address,undefined` a saída é a mesma, sem mensagens do ASan e com `codigo: 0` (T56). Ao compilar junto com `src/musica.c`, o `-Wextra` mostra os dois avisos de `musica_t`, que não afetam o resultado.

### Casos-limite cobertos
- Lista vazia: `salvar` gera arquivo de zero bytes, e `carregar` de um arquivo de zero bytes devolve lista vazia (T49, T52, T54).
- Ordem e duplicatas preservadas; id negativo e duração 0 (T49, T52).
- Campos de 79 bytes (aceitos) e de 80 bytes (rejeitados, sem truncar) (T51, T52, T53).
- `INT_MIN`, `INT_MAX`, sinal `+`, valores fora do intervalo, estouro de `long`, hexadecimal, número decimal e espaços (T52, T53).
- Fim de linha LF, CRLF, última linha sem quebra e CR sobrando (T52, T53).
- Linha vazia, campos ausentes ou extras, campos de texto vazios e duração negativa (T53, T54).
- Linha longa (300 bytes) e NUL embutido em duas posições (T53, T54).
- Registro inválido no `salvar` preserva o arquivo existente (T50, T54).
- Argumentos `NULL` ou vazios, pasta inexistente, diretório no lugar do arquivo e arquivo inexistente (T51, T53, T54).
- Ida e volta: o que o `salvar` grava, o `carregar` reconstrói igual (T52).
- Falha do `carregar` na segunda linha: a lista parcial é destruída (T53).
- Troca da biblioteca com carga que falha: a antiga é preservada (T56).

### O que ainda não foi testado
- Falhas de alocação (`lse_criar`, `musica_criar`, `lse_inserir_fim`) em `biblioteca_carregar`, e falhas de escrita tardia (disco cheio) ou de `fclose` em `biblioteca_salvar`: o kit não injeta essas falhas e não fizemos dublês para elas; o tratamento está no código.
- Lista com carga `NULL` no `salvar`: o código a trata como registro inválido (`musica_valida`), mas não há teste específico.
- Uso concorrente: a função `biblioteca_salvar` usa contexto estático e não é thread-safe, por contrato.
- Arquivos muito grandes (milhares de músicas) e textos com acentos (UTF-8, contados em bytes).
- Substituição atômica do arquivo ao salvar (extensão opcional, não implementada).

### Problemas encontrados
- Com o `salvar` pronto e o `carregar` ainda como stub, `make test_m10` falhava em `test_m10.c:26`; era esperado e passou quando o `carregar` foi implementado.
- Os dois avisos `unused parameter` de `musica_t` continuam ao compilar `src/musica.c` com `-Wextra`; é uma função sem uso, anterior à M09, e preferimos não alterá-la sem o acordo da dupla.
- Os testes do kit não cobrem falhas de alocação nem de escrita tardia (ver o item anterior).

## M11 — Integração e testes finais
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T57 | M11 | `cadastrar` e `listar` | `test_app_biblioteca`: `listar` com biblioteca vazia; `cadastrar 1;Aquarela;Toquinho;240`; `cadastrar 2 ; Asa Branca ; Luiz Gonzaga ; 180` (com espaços ao redor); `listar` | mensagem de biblioteca vazia; as duas músicas entram na ordem e sem os espaços das pontas; `listar` mostra as posições 1 e 2 | igual ao esperado (também com ASan e UBSan) | aprovado |
| T58 | M11 | `cadastrar` (limite) | `test_app_biblioteca`: título de 79 bytes; título de 80 bytes; artista de 80 bytes | 79 bytes é aceito; 80 bytes é rejeitado com `muito longo`, sem cortar o texto; só a música de 79 bytes fica na biblioteca | igual ao esperado | aprovado |
| T59 | M11 | `cadastrar` (entrada inválida) | `test_app_biblioteca`: 10 linhas ruins (sem argumentos, campos faltando, campos demais, id `x`, id `99999999999`, título vazio, artista só com espaços, duração `-5`, duração `1.5`, duração vazia) | todas devolvem erro com mensagem, e a biblioteca continua só com a música já cadastrada | igual ao esperado nas 10 linhas | aprovado |
| T60 | M11 | `cadastrar` (id repetido) | `test_app_biblioteca`: `cadastrar 1;Aquarela;...` e depois `cadastrar 1;Outra;...` | a segunda é recusada com `já existe`; a biblioteca não muda | igual ao esperado | aprovado |
| T61 | M11 | `localizar` (ids duplicados) | `test_app_biblioteca`: arquivo com os ids 1, 2 e 1, carregado com `carregar`; `localizar 1`, `localizar 2` e `selecionar 1` | `localizar 1` mostra as posições 1 e 3 e avisa que o id aparece 2 vezes e que a primeira é a posição 1; `localizar 2` não avisa; `selecionar 1` usa a primeira ocorrência | igual ao esperado | aprovado |
| T62 | M11 | `localizar` (entrada inválida) | `test_app_biblioteca`: `localizar 42`, `localizar`, `localizar abc` e `localizar 5 6` | todas devolvem erro; id inexistente mostra `Nenhuma música com id 42` | igual ao esperado | aprovado |
| T63 | M11 | exclusão não oferecida | `test_app_biblioteca`: com a música 1 tocando e enfileirada, `remover 1`, `excluir 1`, `apagar 1` e `deletar 1` | todas devolvem `comando desconhecido`; a biblioteca e a música atual continuam válidas | igual ao esperado | aprovado |
| T64 | M11 | estruturas vazias | `test_app_biblioteca`: com o player novo, `atual`, `proxima`, `proximo`, `anterior`, `avancar`, `selecionar 1` e `enfileirar 1`; `salvar` da biblioteca vazia | os sete primeiros devolvem erro com mensagem, sem encerrar; `salvar` vazio é aceito | igual ao esperado | aprovado |
| T65 | M11 | `carregar` inválido | `test_app_biblioteca`: duas músicas cadastradas, uma tocando e outra na fila; `carregar` de arquivo com linha inválida e de arquivo inexistente | os dois `carregar` devolvem erro (`A sessão atual não mudou`); a biblioteca, a música atual e a próxima da fila continuam como antes | igual ao esperado | aprovado |
| T66 | M11 | interpretador de comandos | `test_app_biblioteca`: linha vazia e só com espaços; `LISTAR`; `listar extra`; `ajuda`; `ajuda x`; `sair agora`; `sair`; app `NULL` e linha `NULL` | linhas vazias são ignoradas; `LISTAR` é desconhecido; argumentos sobrando dão `uso`; `sair agora` não encerra; `sair` devolve `MP_SAIR`; entradas `NULL` devolvem erro | igual ao esperado | aprovado |
| T67 | M11 | cenário obrigatório | `tests/roteiro_cenario_obrigatorio.txt`: A, B, C; tocar A; enfileirar B e C; `proximo`, `anterior`, `proxima`, `avancar`, `anterior`, `proximo`, `avancar`; `proxima`; `atual`; `salvar`; `carregar`; `listar`; `atual`; `proxima` | toca B, A; a próxima é C; avançar toca B; anterior toca A; próximo toca C; avançar falha; a fila fica vazia; a atual é C; salvar e carregar mantêm A, B e C na ordem; o player novo não tem música atual nem fila | igual ao esperado (também com ASan e UBSan, código 0) | aprovado |
| T68 | M11 | arquivo inválido preserva a sessão | `tests/roteiro_arquivo_invalido.txt`: duas músicas, a 1 tocando e a 2 na fila; `carregar tests/arquivo_invalido.txt`; `carregar build/nao_existe.txt`; `listar`; `atual`; `proxima` | os dois `carregar` falham com `A sessão atual não mudou`; `listar` mostra as 2 músicas; a atual é a 1 e a próxima é a 2 | igual ao esperado (também com ASan e UBSan, código 0) | aprovado |
| T69 | M11 | duas execuções | `tests/roteiro_execucao1.txt` (cadastra 3 músicas, toca a 1, enfileira a 2, salva e sai) e `tests/roteiro_execucao2.txt` (outra execução: `listar`, `carregar`, `listar`, `atual`, `proxima`) | a execução 2 começa com biblioteca vazia; depois do `carregar` tem as 3 músicas, na mesma ordem e com os mesmos campos; fila, histórico e música atual não foram persistidos | igual ao esperado (também com ASan e UBSan, código 0 nas duas) | aprovado |
| T70 | M11 | entradas inválidas na aplicação | `tests/roteiro_entradas_invalidas.txt`: 17 linhas entre `cadastrar` ruins, `localizar` ruins, `listar extra`, `LISTAR`, `remover 1`, `ajuda x` e `sair agora` | uma mensagem de erro ou de uso por linha ruim, sem encerrar; o programa só termina no `sair` final, com código 0 | igual ao esperado (também com ASan e UBSan, código 0) | aprovado |
| T71 | M11 | kit do professor | `make test_m11` e `make test_m11_san` | `M11: integracao aprovada`; o segundo sem diagnóstico do ASan e do UBSan, com `detect_leaks=1` | igual ao esperado nos dois, código 0 | aprovado |
| T72 | M01 a M11 | regressão | `make test` e `make test_missoes` | as missões anteriores continuam passando | `test_pilha: OK`; M03 a M07 passam, M10 e M11 passam; código 0 | aprovado |
| T73 | M11 | memória nos roteiros | aplicativo compilado com `-fsanitize=address,undefined`, executado com cada roteiro por entrada padrão | sem erros de memória e sem vazamento | código 0 nos roteiros do cenário obrigatório, do arquivo inválido e das duas execuções (também no `test_app_biblioteca`) | aprovado |
| T74 | M11 | arquivo padrão, caminho com espaço, linha longa e teclado | manual: `salvar` e `carregar` sem argumento (`data/biblioteca.txt`); `salvar build/minha lista.txt` e `carregar` do mesmo caminho em outra execução; `salvar` e `carregar` com o programa rodando fora da raiz; linha de 300 caracteres; uso interativo no teclado | o arquivo padrão é criado e carregado (2 músicas); o caminho com espaço funciona; fora da raiz os dois comandos dão erro e a sessão continua; a linha longa é rejeitada com mensagem; os comandos respondem no teclado | igual ao esperado | aprovado |

### Como os testes foram executados
A aplicação lê os comandos pela entrada padrão, então os roteiros são arquivos de texto com um comando por linha, usados com `./build/miniplayer < tests/roteiro_X.txt`. O teste próprio `tests/test_app_biblioteca.c` chama `miniplayer_comando` diretamente, captura o que o comando escreve na saída padrão e confere o conteúdo da biblioteca pelo próprio `salvar`, lendo o arquivo gerado.
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_app_biblioteca.c src/miniplayer.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c src/persistencia.c -o build/test_app_biblioteca && ./build/test_app_biblioteca; echo "codigo: $?"
M11 (Joao): testes dos comandos da biblioteca e das entradas invalidas passaram.
codigo: 0
```

### Cenário obrigatório do enunciado
```
$ ./build/miniplayer < tests/roteiro_cenario_obrigatorio.txt; echo "codigo: $?"
```
A saída mostra, na ordem: as três músicas cadastradas; `Tocando` A; B e C enfileiradas; `Tocando` B; `Tocando` A; `Próxima` C; `Tocando` B; `Tocando` A; `Tocando` C; `erro: não há música para avançar (só depois de 'anterior'). Nada mudou.`; `Fila vazia.`; `Atual` C; `Salvas 3 músicas`; `Carregadas 3 músicas ... Reprodução, fila e histórico foram zerados.`; a biblioteca com A, B e C; `Nenhuma música em reprodução.`; `Fila vazia.`; `Encerrando.`; `codigo: 0`. O arquivo salvo (`build/m11_cenario.txt`) tem `1;A;Artista A;100`, `2;B;Artista B;200` e `3;C;Artista C;300`.

### Arquivo inválido preserva a sessão
```
$ ./build/miniplayer < tests/roteiro_arquivo_invalido.txt; echo "codigo: $?"
```
Depois dos dois cadastros, de `Tocando` na música 1 e de `Enfileirada` na 2, os dois `carregar` mostram `erro: não foi possível carregar '...' (arquivo ausente, inválido ou sem memória). A sessão atual não mudou.` Em seguida o `listar` mostra as 2 músicas, `Atual: [id 1]` e `Próxima: [id 2]`, e o programa encerra com `codigo: 0`. O `tests/arquivo_invalido.txt` tem uma linha válida e uma linha `linha invalida`.

### Duas execuções
```
$ ./build/miniplayer < tests/roteiro_execucao1.txt; echo "codigo: $?"
$ cat build/m11_duas_execucoes.txt
1;Aquarela;Toquinho;240
2;Asa Branca;Luiz Gonzaga;180
3;Garota de Ipanema;Tom Jobim;200
$ ./build/miniplayer < tests/roteiro_execucao2.txt; echo "codigo: $?"
```
| Execução | Comando | Resultado |
|---|---|---|
| 1 | `cadastrar` ×3, `selecionar 1`, `enfileirar 2`, `salvar build/m11_duas_execucoes.txt`, `sair` | `Salvas 3 músicas`; `codigo: 0` |
| 2 | `listar` | `Biblioteca vazia.` (processo novo, sem dados) |
| 2 | `carregar build/m11_duas_execucoes.txt` | `Carregadas 3 músicas ... Reprodução, fila e histórico foram zerados.` |
| 2 | `listar` | as 3 músicas, na ordem 1, 2 e 3, com os mesmos campos |
| 2 | `atual` e `proxima` | `Nenhuma música em reprodução.` e `Fila vazia.` (fila e música atual não são persistidas) |

### Bateria completa (regressão, kit e sanitizadores)
```
$ make clean; for c in "make" "make test" "make test_missoes" "make test_m11" "make test_m11_san"; do echo "== $c"; $c > /tmp/saida_m11.tmp 2>&1; echo "codigo: $?"; grep -E "passaram|aprovada|: OK" /tmp/saida_m11.tmp; done
== make
codigo: 0
== make test
codigo: 0
test_pilha: OK
== make test_missoes
codigo: 0
M03: todos os testes passaram.
M04: todos os testes passaram.
M05: todos os testes passaram.
M06: todos os testes passaram.
M07: todos os testes passaram.
M10: testes passaram
M11: integracao aprovada
== make test_m11
codigo: 0
M11: integracao aprovada
== make test_m11_san
codigo: 0
M11: integracao aprovada
```
O `make test_m11_san` compila o teste do professor com ASan e UBSan e o executa com `detect_leaks=1`. Não há mais avisos de compilação: os dois `unused parameter` de `musica_t` (`src/musica.c`) foram eliminados com `(void)c;` e `(void)p;`, sem mudar o comportamento da função.

### Memória (M11)
- Compilador: gcc 15.2.0 (Ubuntu, via WSL, ambiente do João). Ferramenta: AddressSanitizer e UBSan (o ASan inclui o LeakSanitizer).
- O aplicativo inteiro, compilado com `-fsanitize=address,undefined`, passa nos roteiros sem erro de memória e sem vazamento, e o mesmo vale para o `test_app_biblioteca`.
```
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined src/*.c -o build/miniplayer_asan 2>&1 | grep -E "error"; for r in execucao1 execucao2; do ./build/miniplayer_asan < tests/roteiro_$r.txt > /dev/null; echo "asan $r: $?"; done
asan execucao1: 0
asan execucao2: 0
$ gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined tests/test_app_biblioteca.c src/miniplayer.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c src/persistencia.c -o build/test_app_asan 2>&1 | grep -E "error"; ./build/test_app_asan; echo "asan: $?"
M11 (Joao): testes dos comandos da biblioteca e das entradas invalidas passaram.
asan: 0
```
- Ordem da destruição: tanto `miniplayer_destruir` quanto a troca dentro do `carregar` destroem o player antes da biblioteca, e os testes terminam com código 0 sob o ASan.

### Casos-limite cobertos
- Biblioteca vazia nos comandos `listar`, `localizar`, `salvar` e `carregar` de arquivo vazio (T57, T62, T64).
- Título e artista de 79 bytes (aceitos) e de 80 bytes (rejeitados, sem truncar) (T58).
- Id e duração fora do intervalo de `int`, número decimal, duração negativa e campos vazios (T59, T70).
- Id repetido recusado no `cadastrar` e id repetido vindo de arquivo, com a regra da primeira ocorrência (T60, T61).
- Estruturas vazias: sem música atual, sem fila, sem histórico e sem avanço (T64).
- Arquivo inválido e arquivo inexistente preservam biblioteca, música atual e fila (T65, T68).
- Comando desconhecido, maiúsculas, argumentos sobrando, linha vazia e entradas `NULL` (T66, T70).
- Exclusão não oferecida: nenhuma música referenciada pode ser liberada (T63).
- Persistência entre duas execuções e cenário obrigatório do enunciado (T67, T69).
- Arquivo padrão e caminho com espaço no `salvar` e no `carregar`, programa rodando fora da raiz do projeto, linha de comando com mais de 254 caracteres e uso interativo (T74).

### O que ainda não foi testado
- Falhas de alocação nos comandos (`selecionar`, `enfileirar`, `proximo`, `anterior`, `cadastrar`, `carregar`): não há como forçar o `malloc` a falhar no aplicativo; as mensagens `memória insuficiente` estão no código, e a falha de alocação do player só é exercitada em `tests/test_player_falha.c`.
- `musica_criar` não valida o tamanho dos textos (usa `strcpy`): o aplicativo evita o problema validando o tamanho antes (T58), mas a função em si não foi alterada nem testada com texto maior que 79 bytes.

### Problemas encontrados
- Ao compilar o `src/miniplayer.c` com as funções novas, o `gcc` acusou `implicit declaration of function 'isdigit'` e `'isspace'`, porque faltava `#include <ctype.h>`. Foi corrigido com o `#include` e a compilação passou.
- O `data/biblioteca.txt` (arquivo gerado pelo `salvar`) estava versionado no Git, e o `.gitignore` não o ignorava. Passou a ser ignorado e foi retirado do índice com `git rm --cached`.
- `sair` e `ajuda` aceitavam argumentos sobrando em silêncio, ao contrário dos outros comandos. Agora mostram `uso: sair` e `uso: ajuda` (T66, T70).
- A pasta vazia `tests/tests`, criada por engano na M10, foi removida.
- Os dois avisos `unused parameter` de `musica_t` (`src/musica.c`) apareciam desde antes da M09. A função não é chamada em nenhum lugar; com o acordo da dupla, os parâmetros passaram a ser marcados com `(void)c;` e `(void)p;`, o que elimina os avisos sem mudar o comportamento. Depois da mudança, `make test`, `make test_missoes`, `make test_m11`, `make test_m11_san` e o teste próprio passam sem avisos.