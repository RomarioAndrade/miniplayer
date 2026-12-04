# Diário de bordo
## Missão M01 — 11/11
- Integrantes e papéis: João Guilherme Martins (Tester), Romário Andrade (Desenvolvedor)
- Objetivo: Implemtar uma função(`musica_imprimir`) que imprima na saida as informações de uma musica
- O que implementamos:`musica_imprimir`
- Decisão técnica e justificativa: deixamos a `musica_imprimir` recebendo `void *carga`, igual à `musica_destruir`. A ideia é que, mais pra frente, dê pra passar ela direto pra uma função da lista que percorre todas as músicas, sem ter que criar uma função extra só pra converter o tipo.
- Problema encontrado e solução:nenhum
- Evidências de testes:`gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_musica.c src/musica.c -o build/test_musica`\
== build/test_musica ==\
Musica: wasurerarenai - sakanaction , duração: 4
- Próxima ação:implementar a próxima `missão M02`.

## Missão M02 — 13/11
- Integrantes e papéis: João Guilherme Martins (Tester), Romário Andrade (Desenvolvedor)
- Objetivo: fazer a lista funcionar no caso mais simples, que é a lista vazia: criar, ver o tamanho, pegar o primeiro elemento e destruir. Tudo isso no nosso próprio `lse.c`, sem trocar pelo arquivo do kit.
- O que implementamos: as funções `lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir`. Antes de mexer em qualquer coisa fizemos um commit de segurança ("checkpoint antes da M02") e extraímos o pacote da missão com `unzip -n`, pra não correr o risco de sobrescrever nada nosso. Os 4 arquivos entraram em `missoes/M02/` sem problema.
- Decisão técnica e justificativa: a lista não sabe o tipo das cargas, então o `lse_destruir` recebe a função que apaga cada uma (ex.: `musica_destruir`). Com `NULL`, as cargas não são tocadas.
- Problema encontrado e solução: a gente já tinha começado a `lse_criar` e a `lse_tamanho` antes da missão, e o teste até passava, mas olhando com mais cuidado tinha três coisas erradas:
  - a `lse_criar` não conferia se o `malloc` tinha dado certo. Colocamos um `if` pra devolver `NULL` nesse caso;
  - a `lse_tamanho` não tinha `return` quando a lista era `NULL`. O gcc avisava (`control reaches end of non-void function`), mas isso tinha passado despercebido. Agora devolve 0;
  - a `lse_destruir` ainda estava vazia, então a lista nunca era liberada. 
- Evidências de testes: com o stub original do kit (em que a `lse_criar` devolve `NULL`), o teste da M02 parava logo na primeira verificação (`l != NULL`). Depois da implementação rodamos `make -f missoes/M02/Makefile.incremental test_m02` e saiu `M02: teste de contrato passou.`, sem nenhum aviso de compilação.  Os detalhes estão no relatório de testes.
- Próxima ação: partir pra inserção e remoção na lista (M03/M04). Já descomentamos o trecho do `test_lse.c` que testa isso e, por enquanto, ele falha na linha 10, o que é esperado porque essas funções ainda não existem.


## Missão M03 — 16/11
- Integrantes e papéis: João Guilherme Martins (Tester), Romário Andrade (Desenvolvedor)
- Objetivo: construir a lista de verdade: inserir elementos no início, percorrer a lista com uma função callback sem expor os nós (`t_elem`) e testar os casos-limite.
- O que implementamos: `lse_inserir_inicio` e `lse_percorrer` em `src/lse.c`, a declaração de `lse_percorrer` (e do tipo `t_lse_visitar`) em `include/lse.h` e os testes em `missoes/M03/test_m03.c`. `lse_tamanho`, `lse_primeiro` e `lse_destruir` já vinham da M02 e foram só conferidas. Antes de mexer, fizemos um commit de segurança ("checkpoint antes da M03") com a pasta `missoes/M03`.
- Decisão técnica e justificativa:
  - Carga `NULL` é aceita em `lse_inserir_inicio`, como o enunciado permite. O nó existe e conta no `tamanho`. Por isso `lse_primeiro` devolve `NULL` tanto para lista vazia quanto para primeiro elemento com carga `NULL`; para distinguir, usa-se `lse_tamanho`.
  - Se o `malloc` do nó falhar, a função devolve 0 e a lista fica igual.
  - Quem libera o quê: o nó é liberado pela própria lista, em `lse_destruir`; a carga só é liberada se quem chamou passar a função `destruir_carga`.
  - O teste não enxerga `t_elem` (continua só em `lse.c`), então ele confere a lista pelo `lse_percorrer`.
- Problema encontrado e solução:
  - O enunciado declara o tipo como `t_lse_visitar`, mas usa `t_visitar` no protótipo, o que não compila. Usamos `t_lse_visitar` nos dois lugares.
  - A primeira versão de `lse_inserir_inicio` recusava carga `NULL` (`|| c == NULL`), contra o enunciado. Tiramos essa condição.
  - Ao copiar o código, perdemos os asteriscos em `t_elem *novo` e em `/*` de um comentário, o que quebra a compilação. Corrigimos e conferimos.
  - O `gcc` não estava instalado no Windows; compilamos e testamos pelo WSL.
- Evidências de testes: `make -f missoes/M03/Makefile.incremental test_m03` → `M03: todos os testes passaram.`, sem avisos de compilação. Também rodamos com AddressSanitizer e UBSan, sem nenhum erro. Detalhes no relatório de testes.
- Próxima ação: M04 (inserir no fim, remover e buscar). O `tests/test_lse.c` antigo ainda para na linha de `lse_remover_inicio`, o que é esperado até lá.
s
## Missão M04 — 18/11 a 20/11
- Integrantes e papéis: João Guilherme Martins (Tester), Romário Andrade (Desenvolvedor)
- Objetivo: inserir no fim, buscar por chave e remover (do início ou por chave) sem quebrar o encadeamento da lista.
- O que implementamos: em `src/lse.c`, `lse_inserir_fim`, `lse_remover_inicio` e `lse_buscar` (Romário) e `lse_remover` (João, a pedido do Romário, que revisou e concordou com o código). Em `missoes/M04/test_m04.c`, completamos os três trechos que o professor deixou em branco: inserção no fim e busca, remoção do fim e do início, e remoção do início em lista com elementos. Também fizemos duas correções no código existente (ver problemas abaixo).
- Decisão técnica e justificativa:
  - Busca e remoção usam o callback `t_comparador`, para a lista continuar sem conhecer `t_musica`.
  - Remover libera só o nó; a carga volta para quem chamou, que decide se libera.
  - Com chave repetida, busca e remoção agem só na primeira ocorrência.
  - `lse_remover` religa a cadeia e guarda a carga antes do `free`, para nunca ler o nó depois de liberado.
  - Sem ponteiro `fim`, inserir no fim custa O(n); o `fim` fica para a M08.
  - Carga `NULL` continua aceita (decisão da M03), mas isso deixa ambíguo o retorno `NULL` de busca e remoção ("não achou" ou "achou carga NULL"). Os testes não usam carga `NULL` nesses casos e a limitação está registrada em `docs/contratos.md`, junto com a ideia de uma API futura com parâmetro de saída.
  - O enunciado chama o tipo do comparador de `t_comparador_lse`, mas o `lse.h` do projeto usa `t_comparador`. Mantivemos `t_comparador` e não alteramos o cabeçalho.
- Problema encontrado e solução:
  - **`lse_inserir_fim` devolvia `-1` para lista `NULL`**, mas o contrato e o teste do professor (`lse_inserir_fim(NULL,&x)==0`) esperam `0`. O teste da M04 abortava justamente nessa linha. O Romário concordou e passamos a devolver `0`.
  - **`lse_inserir_fim` usava o nó antes de conferir o `malloc`** (escrevia em `novo->prox` e só depois testava `NULL`). Agora confere o `malloc` antes de usar o nó e devolve `0` sem alterar a lista.
  - **`lse_tamanho(NULL)` devolvia `-1`**, mas o contrato da M02 diz `0`. Combinamos com o Romário que o certo é `0` e alinhamos o código com o contrato.
  - **Aviso do compilador `'/*' within comment`** (`-Wcomment`): um comentário `/* TODO M04` ficou sem fechar no fim de `lse_remover_inicio`. Fechamos o comentário (`/* M04 */`).
  - **Erro `redefinition of 'lse_remover'`** ao colar a função: o stub antigo (`return NULL;` com `TODO M04`) ainda estava no arquivo. Apagamos o stub e deixamos só a implementação.
  - **Conflito no `git pull`** nos documentos: o Romário tinha usado `git commit --amend`, e o histórico local e o remoto divergiram. Cancelamos o merge (`git merge --abort`), criamos um branch de segurança (`backup-local-19-11`), conferimos com `git diff` que só o `Makefile` e quatro documentos diferiam e alinhamos com o remoto (`git reset --hard origin/main`), sem perder código.
  - **`Makefile` principal**: a regra do `test_m04` usava variáveis `$(M04_CC)` e `$(M04_CFLAGS)` que nunca eram definidas, então não compilava. Era um teste do Romário que ficou sem reverter. Agora o `Makefile` inclui automaticamente `missoes/M*/Makefile.incremental`; `make test_m02`, `make test_m03`, `make test_m04` e `make test_missoes` funcionam na raiz.
  - Ao colar código no VS Code os asteriscos de ponteiros (`t_elem *novo`) e de comentários às vezes sumiam; conferimos cada trecho colado antes de compilar.
- Evidências de testes:
  - `make -f missoes/M04/Makefile.incremental test_m04` → `M04: todos os testes passaram.` (código de saída 0), sem avisos de compilação depois de preencher os testes (antes aparecia `unused variable` nas funções vazias).
  - Com `-fsanitize=address,undefined` → `M04: todos os testes passaram.`, sem nenhum erro de memória.
  - Regressão: `make test_missoes` roda M02, M03 e M04 e todas passam (`M02: teste de contrato passou.`, `M03: todos os testes passaram.`, `M04: todos os testes passaram.`, código 0). A M03 também passou com ASan/UBSan.
  - Teste falhando antes da correção: `Assertion 'lse_inserir_fim(NULL,&x)==0' failed` (`test_m04.c:80`). Depois da correção, passou. Detalhes no relatório de testes.
- Próxima ação: M05, assim que o professor liberar o pacote da missão. Antes disso, deixar o `CHECKLIST.md` da M04 marcado e fazer o commit final identificável da missão.

## Missão M05 — 23/11 a 24/11
- Integrantes e papéis: João Guilherme Martins (Tester), Romário Andrade (Desenvolvedor)
- Objetivo: inserir um elemento na posição certa de uma lista já ordenada, usando um comparador genérico, sem expor `t_elem` e sem ordenar a lista inteira a cada inserção.
- O que implementamos: `lse_inserir_ordenado` em `src/lse.c` (Romário) e os testes em `missoes/M05/test_m05.c` (João): lista vazia, início, meio e fim com inteiros (`teste_vazia_inicio_meio_fim`), empates estáveis com registros de música (`teste_duplicados_estaveis`) e argumentos inválidos, reinserção e integração com `lse_remover` (`teste_invalido_e_reinsercao`). O kit da M05 foi instalado copiando só a pasta `missoes/M05`, sem substituir `src/lse.c`, `include/lse.h` nem o `Makefile`, e o commit da instalação foi feito antes de implementar.
- Decisão técnica e justificativa:
  - O comparador é chamado como `comparar(carga_existente, carga_nova)`, com duas cargas (na M04 a comparação era entre carga e chave).
  - Empates: o laço avança enquanto `comparar(atual->carga, carga_nova) <= 0`, então o novo elemento entra **depois** dos iguais, preservando a ordem de chegada (estabilidade).
  - A função devolve `0` para lista `NULL`, comparador `NULL` ou falha de `malloc`, e nesses casos a lista não é alterada (o `malloc` é conferido antes de qualquer ligação).
  - A ligação segue a ordem `novo->prox = atual` e depois `inicio = novo` (se `anterior == NULL`) ou `anterior->prox = novo`, para nunca perder o resto da lista.
  - Complexidade: tempo O(n) no pior caso e espaço extra O(1). A lista continua sem ponteiro `fim`.
  - A lista não copia nem libera a carga; nenhuma cópia de `t_musica` é feita.
  - O enunciado cita `t_lse_comparador` nos objetivos, mas a assinatura do contrato usa `t_comparador`, que é o nome que já existe no `lse.h`. Mantivemos `t_comparador` e não alteramos o cabeçalho.
- Problema encontrado e solução:
  - A primeira versão dos testes tinha trocado os `assert(1==0)` do kit por `assert(l)` depois de `lse_destruir`, e o terceiro teste estava comentado. Nenhum chamava `lse_inserir_ordenado`, então passavam sem verificar nada. Substituímos pelos testes completos, que conferem tamanho e ordem ponteiro a ponteiro.
  - O arquivo `lse.c` terminava a função com `/* TODO M05 */`; trocamos por `/* M05 */`, com o aval do Romário.
  - O `valgrind` não está instalado no WSL; a verificação de vazamentos foi feita com o LeakSanitizer, que já vem com o AddressSanitizer.
- Evidências de testes:
  - Kit original, antes de preencher os testes: `Assertion '1==0' failed` em `test_m05.c:20` (código 134).
  - `make test_m05` → `M05: todos os testes passaram.` (código 0), sem avisos de compilação.
  - Regressão: `make test_missoes` roda M02, M03, M04 e M05 e todas passam (código 0).
  - Com `-fsanitize=address,undefined` → `M05: todos os testes passaram.`, sem nenhum erro de memória. Detalhes no relatório de testes.
- Reflexão (questões do enunciado):
  - **Por que inserir no início é O(1) e a inserção ordenada pode ser O(n)?** Inserir no início só mexe em `inicio`, sem procurar nada. Na inserção ordenada é preciso achar a posição, e como a lista encadeada não tem acesso direto a um nó do meio, o laço pode percorrer todos os nós (por exemplo, quando o novo é maior que todos).
  - **Qual o risco de usar critérios diferentes em duas inserções na mesma lista?** A lista deixa de estar ordenada por qualquer critério. Como a função assume que a lista já está ordenada pelo mesmo critério, as inserções seguintes escolhem posições erradas e a ordem não se recupera.
  - **Como o comparador permite ordenar por título, duração ou identificador sem alterar `lse.c`?** O `lse.c` só chama o ponteiro de função que recebe e nunca olha dentro da carga. Para mudar o critério basta passar outra função de comparação (`strcmp` do título, duração ou `id`), e a lista continua sem conhecer `t_musica`.
  - **O que ocorre com a ordem relativa de elementos com chaves iguais?** Ela é mantida: o `<= 0` faz o novo elemento entrar depois dos iguais, então a ordem de chegada é preservada (inserção estável).
- Próxima ação: M06 (pilha como especialização da lista), em 25/11. Antes disso, marcar o `CHECKLIST.md` da M05, atualizar o `README.md` e fazer o commit final da missão.

## Missão M06 — 25/11
- Integrantes: João Guilherme Martins, Romário Andrade
- Objetivo: implementar uma pilha genérica LIFO reutilizando a LSE das M03–M05 por composição, sem duplicar o encadeamento e sem acessar `t_elem`.
- O que implementamos: em `src/pilha.c`, a estrutura privada `struct pilha { t_lse *lista; }`, `pilha_criar` (com tratamento de falha parcial), `pilha_topo` e `pilha_destruir` (Romário), e `pilha_empilhar` e `pilha_desempilhar` (João). Teste próprio em `tests/test_pilha.c` (cenário do enunciado e intercalação conferida contra um vetor-modelo), incluído no `make test`.
- Decisão técnica e justificativa:
  - **Composição:** a pilha guarda um `t_lse *` e usa só as funções de `lse.h`. Assim reaproveita o encadeamento já testado e a representação da lista continua opaca.
  - **Criação em passos:** primeiro `lse_criar`, depois o `malloc` da pilha. Se o segundo falhar, a lista já criada é liberada com `lse_destruir(lista, NULL)`, e não com `free`, porque a lista é um tipo opaco criado pela LSE.
  - **Destruição:** `lse_destruir(p->lista, d)` e depois `free(p)`, nessa ordem, porque o ponteiro da lista está dentro da pilha. O callback é repassado sem alteração: com `NULL` as cargas ficam intactas (referências emprestadas, como as músicas da biblioteca no histórico); com uma função, as cargas são liberadas.
  - **Empilhar/desempilhar no início:** delegam para `lse_inserir_inicio` e `lse_remover_inicio`, ambas O(1).
  - **Topo:** o último empilhado fica no início da lista, então `pilha_topo` devolve `lse_primeiro(p->lista)`, só consultando, sem remover.
  - Complexidade: criar, empilhar, desempilhar e topo O(1); destruir O(n), sem contar o callback.
- Problema encontrado e solução:
  - A primeira versão de `pilha.c` redeclarava `t_elem` e montava um encadeamento próprio (`struct pilha { t_elem *topo; }`), o que o enunciado proíbe. Voltamos à estrutura do kit, com `t_lse *lista`.
  - Faltava `#include <stdlib.h>`, e a compilação falhava com `implicit declaration of function 'malloc'` e `'free'`.
  - Na falha parcial da criação, o código fazia `free(pilha)` dentro de `if (pilha == NULL)`, ou seja, `free(NULL)`, que não faz nada, e a lista criada antes vazava. Trocamos por `lse_destruir(lista, NULL)`. Regra adotada: em uma falha, liberar o que deu certo antes, e não o que acabou de falhar.
  - `pilha_topo` devolvia `p->lista` (o ponteiro da lista) em vez da carga. Compilava sem aviso, porque todo ponteiro vira `void *`, mas o teste falhava com a pilha vazia (`pilha_topo(p)==NULL`). Trocamos por `lse_primeiro(p->lista)`.
- Evidências de testes:
  - `src/pilha.c` compila com `-std=c11 -Wall -Wextra -Wpedantic` sem avisos.
  - Criar e destruir uma pilha vazia (com callback `NULL` e com callback), além de `pilha_destruir(NULL, ...)`, rodou com `-fsanitize=address,undefined` sem erros de memória nem vazamentos, e o callback não foi chamado para a pilha vazia.
  - `pilha_topo` devolve `NULL` para pilha vazia (duas consultas seguidas) e para `NULL`, também sem erros com ASan/UBSan.
  - `make test_missoes`: M02 a M06 passam (`M06: todos os testes passaram.`). `make test`: `test_pilha: OK`. Com ASan/UBSan, sem erros nem vazamentos. Detalhes no relatório de testes (T27–T29).
- Reflexão (questões do enunciado):
  - **Por que inserir e remover no início dá O(1)?** Só se altera `inicio`, sem percorrer nada. Remover no fim de uma LSE é O(n), porque é preciso achar o penúltimo nó.
  - **Por que consultar o topo não pode remover a carga?** Consulta e remoção são operações diferentes: quem só quer olhar o topo perderia o elemento e a pilha mudaria sem ser pedido.
  - **Por que destruir o histórico não deve liberar as músicas?** As músicas pertencem à biblioteca; o histórico só guarda referências. Liberá-las deixaria a biblioteca com ponteiros inválidos (uso após `free` ou liberação dupla).
  - **Composição × duplicação?** Na composição a pilha usa a LSE já testada pela interface pública; duplicar seria reescrever o encadeamento dentro da pilha, com mais código para manter e testar.
- Próxima ação: M07 (histórico e navegação com duas pilhas), em 27/11. A M06 está concluída: checklist marcado, README atualizado e commit final feito.

## Missão M07 — 27/11 a 30/11
- Integrantes e papéis: João Guilherme Martins (Tester), Romário Andrade (Desenvolvedor)
- Objetivo: implementar o histórico e a navegação entre músicas (reproduzir, anterior, avançar) com duas instâncias independentes do TAD Pilha da M06, sem violar o encapsulamento e sem liberar músicas.
- O que implementamos: `include/player.h` e `src/player.c` (Romário): `player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual` e `player_destruir`, com a representação privada `struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; }`. O teste próprio `tests/test_player_falha.c` (João) simula falhas de alocação com uma pilha falsa. O kit foi instalado sem sobrescrever nada, e os testes do professor (`missoes/M07/test_m07.c`) ficaram sem alteração.
- Decisão técnica e justificativa:
  - **Composição:** o `player` usa só a interface pública de `pilha.h`. Não acessa nós, listas nem campos da pilha.
  - **Referências, não cópias:** as pilhas guardam ponteiros para músicas que pertencem à biblioteca (ou ao chamador). `player_destruir` chama `pilha_destruir(..., NULL)` e nunca libera músicas.
  - **"Mesma música" é a mesma referência** (o mesmo endereço), não o mesmo `id`. Reproduzir a música que já é a atual é sucesso sem alteração e preserva o avanço.
  - **Ordem das operações em `anterior` e `avançar`:** consultar o topo da origem, empilhar a música atual no destino (única etapa que pode falhar) e só então desempilhar a origem. Assim, uma falha de alocação deixa o estado intacto e nenhuma música se perde.
  - **`reproduzir`:** empilha a atual no histórico antes de alterar qualquer coisa; só depois seleciona a nova música e esvazia o avanço.
  - **Sem `NULL` nas pilhas:** a primeira reprodução não empilha a atual (`NULL`) e `player_reproduzir` rejeita música `NULL`.
  - **Teste de falhas com pilha falsa:** o kit não simula falhas de alocação, então o teste próprio define uma pilha falsa (vetor simples, com falha programável) e é compilado só com `src/player.c`, sem `src/pilha.c` nem `src/lse.c`.
  - Complexidade: `anterior`, `avançar`, `atual` e `criar` em O(1); `reproduzir` em O(k), com k o tamanho do avanço; `destruir` em O(h + k).
- Problema encontrado e solução:
  - Com o kit da M07 instalado e antes de existir `src/player.c`, `make test_missoes` terminava com `No rule to make target 'src/player.c'`. Era esperado (o enunciado avisa que o teste não compila antes dos novos módulos), e a regressão foi executada missão por missão até o `player.c` ficar pronto.
  - O `Makefile.incremental` da M07 repete as opções de compilação (`-std=c11 -Wall ...` aparece duas vezes na linha do `gcc`). Não afeta o resultado e não foi alterado, porque os arquivos do professor não são modificados.
  - A falha do primeiro `malloc` de `player_criar` (o do próprio `t_player`) não foi simulada; exigiria substituir o `malloc`. No código, essa falha devolve `NULL` antes de qualquer outra alocação.
- Evidências de testes:
  - `make test_m07` → `M07: todos os testes passaram.` (código 0).
  - `make test_missoes` roda M02 a M07 e todas passam (código 0).
  - `tests/test_player_falha.c` → `test_player_falha: OK` (código 0).
  - Com `-fsanitize=address,undefined`, `test_m07.c` e `test_player_falha.c` passam sem nenhum erro de memória. Detalhes no relatório de testes (T30 a T33).
- Reflexão (questões do enunciado):
  - **Por que anterior e avançar custam O(1)?** Cada um só consulta o topo de uma pilha, empilha na outra e desempilha a primeira. Como as pilhas operam no início da lista, nenhuma dessas operações percorre elementos.
  - **Por que selecionar outra música pode custar O(k)?** Ao reproduzir uma música nova, o avanço precisa ser esvaziado, e a pilha só permite desempilhar um elemento por vez: são k desempilhamentos, com k o tamanho do avanço. Sem ramificação (avanço vazio), o custo é O(1).
  - **Como impedir referências pendentes se a biblioteca excluir uma música?** Antes de liberar a música, é preciso retirar todas as referências a ela do histórico, do avanço e da música atual. Como a pilha só dá acesso ao topo, isso exigiria percorrer as pilhas (por exemplo, desempilhando para uma pilha auxiliar e devolvendo só o que não for a música excluída), custando O(n). Outras saídas seriam a biblioteca marcar a música como removida em vez de liberá-la enquanto houver referências, ou guardar `id` em vez de ponteiros. A decisão fica para a missão em que a exclusão segura for pedida.
  - **A mesma música pode aparecer em posições diferentes do histórico?** Sim. O `player` só compara a música nova com a atual, então reproduzir A, B, A, C deixa `A, B, A` no histórico: a mesma referência em duas posições.
- Próxima ação: M08 (fila), assim que o professor liberar o pacote. Antes disso, marcar o `CHECKLIST.md` da M07, atualizar o `README.md` e fazer o commit final da missão.

## Missão M08 — 30/11 a 01/12
- Integrantes e papéis: João Guilherme Martins (Tester), Romário Andrade (Desenvolvedor)
- Objetivo: implementar o TAD Fila (FIFO) por composição sobre a LSE e otimizar a LSE com um ponteiro `fim`, para que enfileirar deixe de percorrer a lista, preservando as invariantes em todas as operações que alteram a lista.
- O que implementamos: `src/fila.c` com a representação privada `struct fila { t_lse *lista; }`. O Romário fez `fila_criar`, `fila_enfileirar` e `fila_desenfileirar`; o João completou `fila_frente` e `fila_destruir` (combinado com o Romário) e fez os testes de regressão e a documentação. O Romário também acrescentou o campo `t_elem *fim` à `struct lse` em `src/lse.c` e fez todas as operações que alteram a lista mantê-lo. O kit foi instalado sem sobrescrever nada, e o teste do professor (`missoes/M08/test_m08.c`) ficou sem alteração; `include/lse.h` e `include/fila.h` também não mudaram.
- Decisão técnica e justificativa:
  - **Composição:** a fila usa só a interface pública da LSE (`lse_inserir_fim`, `lse_remover_inicio`, `lse_primeiro`, `lse_destruir`). Não acessa nós nem campos de `t_lse`.
  - **Entra no fim, sai pelo início:** na lista simplesmente encadeada só o início tem remoção O(1); remover o último nó exigiria achar o anterior, O(n) mesmo com `fim`. Por isso a fila enfileira no fim e desenfileira no início.
  - **`fim` privado:** o campo fica dentro de `src/lse.c`, então a pilha, o player e os testes anteriores continuam funcionando sem alteração.
  - **Criação com falha parcial:** `fila_criar` aloca o `t_fila` e depois a lista; se a lista falhar, libera o `t_fila` antes de devolver `NULL`.
  - **Destruição:** `fila_destruir` destrói primeiro a lista (repassando o callback) e depois libera o `t_fila`, porque o ponteiro da lista está dentro da fila. `fila_desenfileirar` devolve a carga sem liberá-la.
  - **Revisão de todas as mutações:** conferimos `criar`, `inserir_inicio`, `inserir_fim`, `inserir_ordenado`, `remover_inicio`, `remover` e `destruir` contra as invariantes do `fim` (tabela no relatório de testes).
  - Complexidade: `enfileirar` passou de O(n) para O(1); `desenfileirar` e `frente` em O(1); `destruir` em O(n); `inserir_ordenado` e `remover` por chave continuam O(n).
- Problema encontrado e solução:
  - A otimização do `fim` foi feita (commit `0d6542c`, de 30/11) antes de o `test_m08` poder passar, então o registro "antes" não foi feito na hora. Reconstruímos o "antes" pelo Git, com a LSE do commit `20f5a66` (24/11, a última sem `fim`), compilada com a fila atual, sem alterar nenhum arquivo do projeto. Os dois estados passam no `test_m08`.
  - Uma busca no Git pelo texto `t_elem *fim` apontou um commit antigo da M02 (texto parecido); descartamos e achamos o commit certo pelo acesso ao campo `l->fim`.
  - Com `fila_frente` e `fila_destruir` ainda stubs, o `make test_m08` abortava na asserção de `test_m08.c:26`; ficou resolvido ao implementá-las.
  - A falha de `malloc` em `fila_criar` e em `lse_inserir_fim` não foi simulada (o kit não injeta falhas); o tratamento foi conferido só por inspeção do código.
- Evidências de testes:
  - `make test_m08` → `M08: testes aprovados` (código 0), com a LSE atual e também com a LSE antiga (sem `fim`).
  - `make test_missoes` roda M02 a M08 e todas passam (código 0).
  - Com `-fsanitize=address,undefined`, `test_m08.c` passa sem nenhum erro de memória. Detalhes, a justificativa por inspeção e a tabela do `fim` no relatório de testes (T34 a T39).
- Reflexão:
  - **Por que enfileirar no fim e desenfileirar no início?** Porque na lista simplesmente encadeada só o início permite remover em O(1). Se a fila enfileirasse no início e desenfileirasse no fim, remover exigiria percorrer a lista até o penúltimo nó, mesmo com o ponteiro `fim`.
  - **Por que enfileirar custava O(n) e passou a O(1)?** Antes, `lse_inserir_fim` percorria a lista até o último nó (n-1 passos). Com o `fim`, ele liga o novo nó direto em `fim->prox` e atualiza `fim`: um número fixo de operações, que não depende do tamanho da lista.
  - **O que acontece se uma operação esquecer de atualizar o `fim`?** Remover o último nó sem ajustar o `fim` deixaria um ponteiro para um nó liberado, e o próximo enfileirar escreveria em memória já liberada; inserir em lista vazia sem definir `fim` deixaria `fim == NULL` e o enfileirar seguinte acessaria `NULL->prox`. Por isso revisamos todas as operações que alteram a lista.
  - **Qual o custo da otimização?** Um ponteiro a mais por lista e a obrigação de manter o `fim` correto em todas as mutações; em troca, a interface pública da LSE não mudou e o enfileirar ficou O(1).
- Próxima ação: marcar o `CHECKLIST.md` da M08, atualizar o `README.md` e fazer o commit final da missão. Depois, M09 (integração da fila com o player).

INÍCIO (não copie esta linha)
## Missão M09 — 02/12 a 04/12
- Integrantes e papéis: João Guilherme Martins (Tester), Romário Andrade (Desenvolvedor)
- Objetivo: integrar a fila FIFO da M08 ao controlador `player` da M07, com `player_enfileirar`, `player_proxima` e `player_proximo`, sem quebrar as operações anteriores e sem o player liberar músicas (a biblioteca continua dona delas).
- O que implementamos: o Romário declarou as três funções em `include/player.h` e, em `src/player.c`, acrescentou o campo privado `t_fila *reproducao`, atualizou `player_criar` e `player_destruir` e fez `player_enfileirar` e `player_proxima`. Ele também ampliou o `tests/test_player_falha.c` com uma fila falsa e três casos novos de falha, acrescentou `src/fila.c` ao alvo da M07 no Makefile principal e escreveu a arquitetura da M09. O João, a pedido do Romário, implementou `player_proximo` e fez a demonstração com biblioteca (`tests/demo_m09.c`), os contratos, o relatório de testes e este diário. O kit foi instalado sem sobrescrever nada, e o teste do professor (`missoes/M09/test_m09.c`) ficou sem alteração.
- Decisão técnica e justificativa:
  - **Composição:** o `player` guarda a fila ao lado das duas pilhas e usa só as interfaces públicas de `pilha.h` e `fila.h`. As pilhas cuidam da navegação (voltar e avançar no que já tocou) e a fila cuida do que vem depois; os dois mecanismos são independentes.
  - **Referências, não cópias:** a fila guarda ponteiros para músicas da biblioteca, e `player_destruir` usa destruidor `NULL` nas três estruturas, então nunca libera músicas. Duplicatas na fila são permitidas e nenhuma estrutura guarda `NULL`.
  - **Ordem em `player_proximo`:** consultar a frente (`fila_frente`), reproduzir (`player_reproduzir`) e só então retirar (`fila_desenfileirar`). A reprodução é a única etapa que pode falhar (alocação ao empilhar a atual no histórico); como a retirada não aloca, uma falha deixa a música na fila e o estado intacto.
  - **Reuso do contrato da M07:** `player_proximo` chama `player_reproduzir`, então herda o comportamento: se a música da frente já é a atual, só consome a entrada; se for outra, empilha a atual no histórico e esvazia o avanço.
  - **Falha na criação:** `player_criar` libera só o que já tinha dado certo (as duas pilhas e o `t_player`), conforme o ponto da falha.
  - **Teste de falhas com dublês:** o kit não simula falha de alocação, então `tests/test_player_falha.c` troca pilha e fila por versões falsas (vetor simples, com falhas programáveis) e é compilado só com `src/player.c`.
  - Complexidade: `enfileirar` e `proxima` em O(1) (graças ao `fim` da M08); `proximo` em O(k + 1), com k entradas do avanço a esvaziar quando a música muda; `anterior` e `avancar` em O(1); `destruir` em O(h + a + q).
- Problema encontrado e solução:
  - O `player_proximo` começou como stub e chamava `fila_frente` com o player no lugar da fila (tipos incompatíveis), então `make test_m09` não compilava direito. Foi resolvido com a implementação real (consultar, reproduzir e desenfileirar).
  - Como `src/player.c` passou a usar a fila, o teste da M07 deixou de linkar (`undefined reference to fila_frente`). O Romário resolveu no Makefile principal, acrescentando `src/fila.c` aos pré-requisitos do alvo da M07, sem alterar o `Makefile.incremental` do professor.
  - Durante a implementação, o Romário corrigiu dois erros: `player_proxima` usava `fila_desenfileirar` (retirava a música) e passou a usar `fila_frente`; e a falha de `fila_criar` não liberava as duas pilhas.
  - Ao compilar a demonstração com `src/musica.c`, o `-Wextra` mostra dois avisos `unused parameter` em `musica_t` (função não usada, anterior à M09). Não afetam o resultado, e por enquanto não alteramos o arquivo.
  - A falha do `malloc` do próprio `t_player` não é simulada; no código, `player_criar` devolve `NULL` antes de qualquer outra alocação.
- Evidências de testes:
  - `make test_m09` → `M09: testes aprovados.` (código 0).
  - `make test_missoes` roda M02 a M09 e todas passam (código 0).
  - `tests/test_player_falha.c` → `test_player_falha: OK` (código 0).
  - Com `-fsanitize=address,undefined`, `test_m09.c`, `test_player_falha.c` e `tests/demo_m09.c` passam sem nenhum erro de memória.
  - A demonstração mostra o roteiro do enunciado com os retornos 1, 1, 1, 1, 1, 1, 0. Detalhes no relatório de testes (T40 a T48).
- Reflexão:
  - **Como a ordem das operações preserva o estado se a alocação falhar?** Em `player_proximo`, a única etapa que pode falhar é empilhar a música atual no histórico, dentro de `player_reproduzir`. Ela vem **antes** de retirar a música da fila. Se falhar, nada foi retirado nem alterado, e a música continua na frente; retirar depois não aloca e não falha. Na ordem inversa (retirar e depois reproduzir), uma falha faria a música sair da fila sem ser tocada e se perderia. É o mesmo princípio de `anterior` e `avançar` na M07: primeiro consultar, depois efetivar.
  - **Por que avançar no histórico não é consumir a fila?** São mecanismos diferentes: `avançar` desfaz um `anterior` (anda na pilha do avanço), e `próximo` toca o que o usuário pediu para tocar em seguida (anda na fila). No exemplo do enunciado, depois do segundo `próximo` o avanço fica vazio, e o `avançar` falha mesmo que a fila tivesse músicas.
  - **Por que `player_proximo` custa O(k + 1)?** Consultar e retirar da fila custam O(1), mas, se a música da frente é diferente da atual, `player_reproduzir` esvazia o avanço, que tem k entradas, uma a uma (a pilha só permite desempilhar um elemento por vez).
  - **Por que o player não libera as músicas?** Porque elas pertencem à biblioteca; se o player as liberasse, a biblioteca ficaria com ponteiros inválidos ou as liberaria de novo, e uma música presente várias vezes na fila seria liberada mais de uma vez. A demonstração confirma que a biblioteca libera cada música uma única vez.
- Próxima ação: A próxima missão (persistência em arquivos), quando o professor liberar o pacote.