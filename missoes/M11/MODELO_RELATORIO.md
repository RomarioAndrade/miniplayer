# Evidências M11
Dupla: João Guilherme Franco de Sá Martins e Romário Roberto de Pádua Andrade | Commit: 3470d68 (código e testes; os commits seguintes só alteram este relatório e o checklist) | Ambiente: gcc 15.2.0, Ubuntu via WSL (João); Debian com gcc 14.2.0 (Romário)

Os resultados abaixo foram executados pelo João no ambiente acima. Os detalhes de cada teste (IDs T57 a T74), com comandos e saídas, estão em `docs/relatorio-testes.md`.

| Caso/comando | Esperado | Obtido | Status | Evidência |
|---|---|---|---|---|
| make test | aprovação | código 0; `test_pilha: OK`; sem avisos de compilação | aprovado | T72 |
| make test_missoes | aprovação | código 0; M03 a M07 `todos os testes passaram`, `M10: testes passaram`, `M11: integracao aprovada` | aprovado | T72 |
| make test_m11 | aprovação | código 0; `M11: integracao aprovada` | aprovado | T71 |
| make test_m11_san | sem diagnósticos | código 0; `M11: integracao aprovada` com ASan, UBSan e `detect_leaks=1`, sem nenhum diagnóstico | aprovado | T71 |
| duas execuções | biblioteca recuperada | execução 1 salva 3 músicas; execução 2 começa vazia e, com `carregar`, recupera as 3 músicas na mesma ordem e com os mesmos campos; fila, histórico e música atual não são persistidos; código 0 nas duas | aprovado | T69 (`tests/roteiro_execucao1.txt` e `tests/roteiro_execucao2.txt`) |
| arquivo inválido | sessão preservada | `carregar` de arquivo com linha inválida e de arquivo inexistente: erro com `A sessão atual não mudou`; `listar` mostra as 2 músicas, a atual é a 1 e a próxima da fila é a 2 | aprovado | T65, T68 (`tests/roteiro_arquivo_invalido.txt`) |
| teste próprio | definir | `tests/test_app_biblioteca.c`: 10 casos (T57 a T66), incluindo título de 79 bytes aceito e de 80 bytes rejeitado, id duplicado vindo de arquivo e exclusão não oferecida; passa (código 0), também com ASan e UBSan | aprovado | T57 a T66 |
| cenário obrigatório do enunciado | fluxo A, B, C completo | `./build/miniplayer < tests/roteiro_cenario_obrigatorio.txt`: sequência conforme o enunciado (o último `avancar` falha, a fila fica vazia); depois de salvar e carregar, A, B e C na ordem e player vazio; código 0, também com ASan | aprovado | T67 |
| entradas inválidas na aplicação | erro sem encerrar | `tests/roteiro_entradas_invalidas.txt`: uma mensagem por linha ruim; encerra só no `sair`, com código 0; sem diagnóstico do ASan | aprovado | T70 |
| aplicação com ASan e UBSan | sem diagnósticos | roteiros do cenário obrigatório, do arquivo inválido e das duas execuções: código 0 e nenhuma mensagem | aprovado | T73 |
| uso manual | comandos respondem | arquivo padrão `data/biblioteca.txt`, caminho com espaço, programa rodando fora da raiz (erro com sessão intacta), linha de 300 caracteres e uso no teclado | aprovado | T74 |

## Defeitos e correções
| Defeito | Como apareceu | Correção |
|---|---|---|
| Faltava `#include <ctype.h>` em `src/miniplayer.c` | o `gcc` acusou `implicit declaration of function 'isdigit'` e `'isspace'` | acrescentado o `#include` |
| `data/biblioteca.txt` (arquivo gerado pelo `salvar`) estava versionado e o `.gitignore` não o ignorava | `git ls-files data` listava o arquivo | arquivo retirado do índice (`git rm --cached`) e adicionado ao `.gitignore` |
| `sair` e `ajuda` aceitavam argumentos sobrando em silêncio | o roteiro de entradas inválidas mostrou a diferença para os outros comandos | passaram a mostrar `uso: sair` e `uso: ajuda` e a devolver erro (T66, T70) |
| avisos `unused parameter` em `musica_t` (`src/musica.c`) | todo programa compilado com esse arquivo e `-Wextra` | parâmetros marcados com `(void)c;` e `(void)p;`, com o acordo da dupla; depois disso, `make`, `make test`, `make test_missoes`, `make test_m11`, `make test_m11_san` e o teste próprio passam sem avisos |
| laço de registro da bateria escrevia o resumo em `build/` | `make clean` apaga a pasta, e os cinco alvos mostraram código 1 sem rodar | resumo passou a ser gravado em `/tmp` e a bateria foi refeita do zero, com `codigo: 0` nos cinco alvos |
| pasta vazia `tests/tests`, criada por engano na M10 | apareceu no pacote de entrega | removida |

Revisão dos comandos do player e de arquivo (Romário) com os roteiros T64, T65, T67 e T68: nenhum defeito encontrado.

## Limitações e pendências
Pendências: nenhuma. Limitações reais:
- **`musica_criar` sem validação de tamanho:** a função da M01 copia os textos com `strcpy`. A aplicação a protege validando antes e rejeitando o que passa de 79 bytes (T58), mas a função em si não foi alterada nem testada com texto maior.
- **Sem exclusão de músicas:** uma música pode estar ao mesmo tempo como atual, no histórico, no avanço e na fila, e o player não oferece como removê-la dessas estruturas. Por isso a aplicação não tem comando de exclusão (T63).
- **Falhas de alocação nos comandos não exercitadas:** não há como forçar o `malloc` a falhar no aplicativo. As mensagens `memória insuficiente` estão no código; só a falha de alocação do player é testada (`tests/test_player_falha.c`).
- **ASan e UBSan:** a ausência de diagnóstico não prova a ausência de defeitos; eles só veem os caminhos que os testes executam.
- **Persistência:** só a biblioteca é salva (formato da M10, sem escape: título ou artista com `;` não pode ser cadastrado; os limites contam bytes, não caracteres). A aplicação não salva sozinha ao sair, e um erro de E/S no meio do `salvar` pode deixar o arquivo parcial (a substituição atômica não foi implementada).
- **Arquivo padrão relativo à pasta de execução:** `data/biblioteca.txt` só é encontrado se o programa rodar na raiz do projeto (fora dela, `salvar` e `carregar` mostram erro e a sessão continua).
- **Ids duplicados:** só entram por arquivo; os comandos por id usam sempre a primeira ocorrência (o `localizar` mostra todas).
- **Contexto estático dos percursos:** `listar`, `localizar` e `salvar` guardam o contexto em variáveis `static`; a solução é sequencial, não reentrante e não thread-safe.
- **Comandos diferenciam maiúsculas de minúsculas** (`LISTAR` é um comando desconhecido).

## Roteiro de demonstração M12
Antes: na raiz do projeto, `make clean && make` e `rm -f data/biblioteca.txt`. Duração estimada: 6 a 7 minutos.
| Passo | O que digitar ou rodar | O que mostrar |
|---|---|---|
| 1. Testes | `make test_missoes && make test_m11 && make test_m11_san` | regressão e kit do professor passam, com ASan e UBSan |
| 2. Execução 1 | `./build/miniplayer`; `ajuda` | a lista de comandos (gerada pela tabela `comandos[]`) |
| 3. Biblioteca | `cadastrar 1;Aquarela;Toquinho;240`; `cadastrar 2;Asa Branca;Luiz Gonzaga;180`; `cadastrar 3;Garota de Ipanema;Tom Jobim;200`; `listar`; `localizar 2` | cadastro, lista com posições e busca por chave |
| 4. Entradas inválidas | `cadastrar 2;Repetida;Artista;10`; `cadastrar x;A;B;1`; `remover 1` | id repetido recusado, id inválido, exclusão não oferecida; o programa não encerra |
| 5. Navegação e fila | `selecionar 1`; `enfileirar 2`; `enfileirar 3`; `proximo`; `anterior`; `proxima`; `avancar`; `anterior`; `proximo`; `avancar`; `proxima`; `atual` | o cenário obrigatório: toca B, volta a A, a próxima continua C, avançar para B, de novo A, próximo C, avançar falha, fila vazia |
| 6. Salvar | `salvar`; `sair`; `cat data/biblioteca.txt` | o formato M10, uma música por linha |
| 7. Execução 2 | `./build/miniplayer`; `listar`; `carregar`; `listar`; `atual`; `proxima` | processo novo começa vazio; `carregar` recupera as 3 músicas na mesma ordem; fila e música atual não são persistidas |
| 8. Arquivo inválido | `carregar tests/arquivo_invalido.txt`; `listar` | erro com `A sessão atual não mudou`; a biblioteca continua com as 3 músicas |
| 9. Memória | `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude -fsanitize=address,undefined src/*.c -o build/miniplayer_asan && ./build/miniplayer_asan < tests/roteiro_cenario_obrigatorio.txt > /dev/null; echo "asan: $?"` | `asan: 0` |

Decisões técnicas que cada integrante explica:
- **João:** o `cadastrar` valida os campos **antes** de chamar `musica_criar`, porque ela usa `strcpy` sem checar o tamanho, e **rejeita** textos com mais de 79 bytes em vez de cortá-los (coerente com a M10). Também explica por que a aplicação não oferece exclusão.
- **Romário:** a ordem do `carregar` (criar a biblioteca nova e o player novo antes de trocar, destruir o player antigo antes da biblioteca antiga), que preserva a sessão quando o arquivo é inválido.