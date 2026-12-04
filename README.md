# MiniPlayer — ICC002 (2026/2)
Projeto integrador progressivo, em duplas, em C. Reprodução **simulada**.

## Integrantes
- João Guilherme Franco de Sá Martins
- Romário Roberto de Pádua Andrade

## Compilação e Execução
`make` e `./build/miniplayer`.

## Testes
`make test`. **ATENÇÃO:** os testes estão preparados para falhar até que os stubs sejam implementados. Isso é intencional. Comece com `make build/test_musica && ./build/test_musica`.

## Contratos
- `void *carga` é genérico; a lista não conhece `t_musica`.
- A lista possui os nós, **não** as cargas, salvo quando `lse_destruir` recebe callback destruidor.
- Remover devolve a carga e libera apenas o nó.
- Pilha e fila reutilizam `lse_*`, sem manipular `t_elem`.
- Biblioteca possui as músicas; histórico e fila só as referenciam.
- Antes de liberar uma música, remover referências a ela de fila e histórico.

## Como documentar
Preencher `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md` e `docs/relatorio-testes.md` a cada missão. Ver `GUIA_ESTUDANTE.md`.

## Estado atual (M09)
- Missões concluídas: M01 (música), M02 (lista vazia), M03 (inserção no início e percurso), M04 (inserção no fim, busca e remoção) e M05 (inserção ordenada genérica) da lista simplesmente encadeada (`src/lse.c`); M06 (pilha LIFO por composição sobre a LSE, `src/pilha.c`); M07 (histórico e navegação entre músicas com duas pilhas, `src/player.c`); M08 (fila FIFO por composição sobre a LSE, `src/fila.c`, e LSE com ponteiro `fim`, que torna o enfileirar O(1)); M09 (fila de reprodução no player, com `player_enfileirar`, `player_proxima` e `player_proximo`).
- Ainda não implementado: persistência em arquivos (próxima missão).

## Como executar os testes das missões
Na raiz do projeto:
- `make test_m02` … `make test_m09`: testes de cada missão.
- `make test_missoes`: testes de todas as missões (regressão); passam M02 a M09.
- `make test`: inclui o teste próprio da pilha (`tests/test_pilha.c`).
- Teste próprio do player (falhas de alocação, com pilha falsa): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_player_falha.c src/player.c -o build/test_player_falha && ./build/test_player_falha`
- Também funciona sem o Makefile principal: `make -f missoes/M09/Makefile.incremental test_m09`.
- Para detectar erros de memória: compile com `-fsanitize=address,undefined`.
- Demonstração da M09 (player com biblioteca): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/demo_m09.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c -o build/demo_m09 && ./build/demo_m09`