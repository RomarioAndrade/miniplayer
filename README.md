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

## Estado atual (M10)
- Missões concluídas: M01 (música), M02 (lista vazia), M03 (inserção no início e percurso), M04 (inserção no fim, busca e remoção) e M05 (inserção ordenada genérica) da lista simplesmente encadeada (`src/lse.c`); M06 (pilha LIFO por composição sobre a LSE, `src/pilha.c`); M07 (histórico e navegação entre músicas com duas pilhas, `src/player.c`); M08 (fila FIFO por composição sobre a LSE, `src/fila.c`, e LSE com ponteiro `fim`, que torna o enfileirar O(1)); M09 (fila de reprodução no player, com `player_enfileirar`, `player_proxima` e `player_proximo`); M10 (persistência da biblioteca em arquivo texto, com `biblioteca_salvar` e `biblioteca_carregar` em `src/persistencia.c`).
- Formato do arquivo da biblioteca: uma música por linha, `id;título;artista;duração`. Título e artista têm de 1 a 79 bytes, sem `;`, CR, LF ou NUL; a duração não é negativa. A fila, o histórico e a música atual não são persistidos. Próxima missão: M11 (integração e testes finais).

## Como executar os testes das missões
Na raiz do projeto:
- `make test_m02` … `make test_m10`: testes de cada missão.
- `make test_missoes`: testes de todas as missões (regressão); passam M02 a M10.
- `make test`: inclui o teste próprio da pilha (`tests/test_pilha.c`).
- Teste próprio do player (falhas de alocação, com pilha falsa): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_player_falha.c src/player.c -o build/test_player_falha && ./build/test_player_falha`
- Também funciona sem o Makefile principal: `make -f missoes/M10/Makefile.incremental test_m10`.
- Para detectar erros de memória: compile com `-fsanitize=address,undefined`.
- Demonstração da M09 (player com biblioteca): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/demo_m09.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c -o build/demo_m09 && ./build/demo_m09`
- Testes próprios da M10 (salvar e carregar): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_salvar.c src/persistencia.c src/lse.c src/musica.c -o build/test_salvar && ./build/test_salvar` e `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_carregar.c src/persistencia.c src/lse.c src/musica.c -o build/test_carregar && ./build/test_carregar` (é preciso que a pasta `build/` exista).
- Demonstração da M10 em duas execuções (salvar, encerrar e carregar): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/demo_m10.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c src/persistencia.c -o build/demo_m10 && ./build/demo_m10 salvar && ./build/demo_m10 carregar`