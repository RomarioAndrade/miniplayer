# MiniPlayer — ICC002 (2026/2)
Projeto integrador progressivo, em duplas, em C. Reprodução **simulada**.

## Integrantes
- João Guilherme Franco de Sá Martins
- Romário Roberto de Pádua Andrade

## Compilação e Execução
Compile com `make` e execute com `./build/miniplayer` **na raiz do projeto** (o arquivo padrão `data/biblioteca.txt` é relativo à pasta onde o programa roda). A aplicação lê comandos do terminal, um por linha, e a reprodução é simulada. Ela também lê de um arquivo, por exemplo `./build/miniplayer < tests/roteiro_cenario_obrigatorio.txt`.

## Comandos da aplicação
Digite `ajuda` para ver a lista. Os nomes dos comandos diferenciam maiúsculas de minúsculas.
| Comando | O que faz |
|---|---|
| `cadastrar id;título;artista;duração` | cadastra uma música (título e artista de 1 a 79 bytes; textos maiores são rejeitados) |
| `listar` | mostra a biblioteca, com a posição de cada música |
| `localizar <id>` | mostra as músicas com esse id; se o id se repete, mostra todas e avisa |
| `selecionar <id>` | toca a música com esse id |
| `atual` | mostra a música tocando |
| `enfileirar <id>` | coloca a música no fim da fila |
| `proximo` | tira a próxima da fila e a toca |
| `proxima` | só mostra a próxima da fila |
| `anterior` | volta para a música anterior |
| `avancar` | desfaz o último `anterior` |
| `salvar [arquivo]` | grava a biblioteca (padrão: `data/biblioteca.txt`) |
| `carregar [arquivo]` | troca a biblioteca pela do arquivo e zera o player |
| `ajuda` | mostra os comandos |
| `sair` | encerra o programa |

- **Ids duplicados:** só podem vir de um arquivo carregado, pois o `cadastrar` recusa um id existente. Os comandos por id usam a **primeira** ocorrência, e o `localizar` mostra todas.
- **Exclusão:** a aplicação não oferece exclusão, então nenhuma música referenciada pelo player pode ser liberada.
- **Persistência:** só a biblioteca é salva (formato da M10). Fila, histórico e música atual não são salvos, e o `carregar` recomeça com um player vazio.
- **Erros:** entrada inválida, estrutura vazia ou arquivo inválido mostram uma mensagem e a sessão continua.

## Testes
`make test` roda os testes próprios da música e da pilha (`tests/test_musica.c` e `tests/test_pilha.c`); todos devem passar. A bateria completa, com as missões e a M11, está em "Como executar os testes das missões".

## Contratos
- `void *carga` é genérico; a lista não conhece `t_musica`.
- A lista possui os nós, **não** as cargas, salvo quando `lse_destruir` recebe callback destruidor.
- Remover devolve a carga e libera apenas o nó.
- Pilha e fila reutilizam `lse_*`, sem manipular `t_elem`.
- Biblioteca possui as músicas; histórico e fila só as referenciam.
- Antes de liberar uma música, remover referências a ela de fila e histórico.

## Como documentar
Preencher `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md` e `docs/relatorio-testes.md` a cada missão. Ver `GUIA_ESTUDANTE.md`.

## Estado atual (M11)
- Missões concluídas: M01 (música), M02 (lista vazia), M03 (inserção no início e percurso), M04 (inserção no fim, busca e remoção) e M05 (inserção ordenada genérica) da lista simplesmente encadeada (`src/lse.c`); M06 (pilha LIFO por composição sobre a LSE, `src/pilha.c`); M07 (histórico e navegação entre músicas com duas pilhas, `src/player.c`); M08 (fila FIFO por composição sobre a LSE, `src/fila.c`, e LSE com ponteiro `fim`, que torna o enfileirar O(1)); M09 (fila de reprodução no player, com `player_enfileirar`, `player_proxima` e `player_proximo`); M10 (persistência da biblioteca em arquivo texto, com `biblioteca_salvar` e `biblioteca_carregar` em `src/persistencia.c`); M11 (integração e testes finais): aplicação de terminal `build/miniplayer` (`src/miniplayer.c` e `src/main.c`) que reúne biblioteca, player e persistência, com tratamento de entradas inválidas, teste próprio (`tests/test_app_biblioteca.c`) e roteiros de sistema (`tests/roteiro_*.txt`). Nenhum TAD novo foi criado e as interfaces da M01 a M10 não mudaram. Não há exclusão de músicas (limitação assumida).
- Formato do arquivo da biblioteca: uma música por linha, `id;título;artista;duração`. Título e artista têm de 1 a 79 bytes, sem `;`, CR, LF ou NUL; a duração não é negativa. A fila, o histórico e a música atual não são persistidos. Próxima etapa: M12 (apresentação).
## Como executar os testes das missões
Na raiz do projeto:
- `make test_m02` … `make test_m11`: testes de cada missão.
- `make test_missoes`: testes de todas as missões (regressão); passam M02 a M11.
- `make test`: inclui o teste próprio da pilha (`tests/test_pilha.c`).
- Teste próprio do player (falhas de alocação, com pilha falsa): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_player_falha.c src/player.c -o build/test_player_falha && ./build/test_player_falha`
- Também funciona sem o Makefile principal: `make -f missoes/M10/Makefile.incremental test_m10`.
- Para detectar erros de memória: compile com `-fsanitize=address,undefined`.
- Demonstração da M09 (player com biblioteca): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/demo_m09.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c -o build/demo_m09 && ./build/demo_m09`
- Testes próprios da M10 (salvar e carregar): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_salvar.c src/persistencia.c src/lse.c src/musica.c -o build/test_salvar && ./build/test_salvar` e `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_carregar.c src/persistencia.c src/lse.c src/musica.c -o build/test_carregar && ./build/test_carregar` (é preciso que a pasta `build/` exista).
- Demonstração da M10 em duas execuções (salvar, encerrar e carregar): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/demo_m10.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c src/persistencia.c -o build/demo_m10 && ./build/demo_m10 salvar && ./build/demo_m10 carregar`
- Teste de integração do professor: `make test_m11` e, com AddressSanitizer e UBSan (`detect_leaks=1`), `make test_m11_san`.
- Teste próprio da M11 (comandos da biblioteca e entradas inválidas): `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_app_biblioteca.c src/miniplayer.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c src/persistencia.c -o build/test_app_biblioteca && ./build/test_app_biblioteca` (é preciso que a pasta `build/` exista).
- Roteiros de sistema (a aplicação lê a entrada padrão; rode depois do `make`): `./build/miniplayer < tests/roteiro_cenario_obrigatorio.txt`, `./build/miniplayer < tests/roteiro_arquivo_invalido.txt` e `./build/miniplayer < tests/roteiro_entradas_invalidas.txt`.
- Duas execuções (salvar numa e carregar em outra): `./build/miniplayer < tests/roteiro_execucao1.txt` e depois `./build/miniplayer < tests/roteiro_execucao2.txt`.
- Aplicação com ASan e UBSan: `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined src/*.c -o build/miniplayer_asan && ./build/miniplayer_asan < tests/roteiro_cenario_obrigatorio.txt > /dev/null`