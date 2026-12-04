# MiniPlayer — M10: Persistência da biblioteca

ICC002 | 04/12/2026 | Duplas | 100 minutos

## Desafio
Salvar a biblioteca em arquivo textual e reconstruí-la em outra execução. A fila, o histórico e a música atual não são persistidos. Não grave ponteiros, nós ou imagens binárias de structs. Preserve a interface da LSE e do player.

## Interface nova
Crie `include/persistencia.h` (com proteção de inclusão e `#include "lse.h"`) e `src/persistencia.c`:

```c
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);
t_lse *biblioteca_carregar(const char *caminho);
```

Salvar retorna 1 se todas as escritas e o fechamento tiverem sucesso; 0 em erro. Não modifica a lista nem as músicas. Carregar retorna uma nova lista proprietária das músicas, ou NULL em qualquer erro, inclusive arquivo inexistente. Arquivo vazio válido retorna lista vazia. Argumentos NULL ou caminho vazio são inválidos. A biblioteca de entrada deve conter referências válidas a músicas, sem cargas NULL. Não há exigência de unicidade de IDs nesta missão.

## Formato textual M10
Uma música por linha, na ordem da lista, com quatro campos separados por `;`:

```text
1;Aquarela;Toquinho;240
2;Asa Branca;Luiz Gonzaga;180
```

Campos: id (int decimal), título, artista, duração (int decimal em segundos, não negativa). Título e artista: 1 a 79 bytes, sem `;`, CR, LF ou NUL. Inteiros devem estar no intervalo de int; id pode ser negativo. Aceite LF, CRLF e última linha sem quebra. Rejeite linhas vazias, campos extras, ausentes, números inválidos ou fora do intervalo e linhas longas. Arquivo de zero bytes representa biblioteca vazia. Não há cabeçalho. Preserve ordem e duplicatas. Não trunque campos. Use `strtol` com verificação de intervalo e consumo integral (sinal opcional e dígitos decimais, sem espaços nos números).

## Etapa A — salvar
Use `fopen`, `fprintf`, `fclose` e `lse_percorrer`. O callback existente recebe somente a carga: mantenha um contexto privado temporário com FILE* e indicador de erro; reinicialize-o a cada chamada. Esta solução é sequencial, não reentrante e não thread-safe. Valide todos os registros antes de abrir com `w`, usando percurso de validação. Verifique o retorno de cada escrita e de fclose. Erro de E/S pode deixar arquivo parcial; substituição atômica é extensão opcional.

## Etapa B — carregar
Abra com `r`, leia linhas com limite e detecte excesso (um buffer de 256 bytes comporta registros válidos em Linux com int de 32 bits). Para detectar NUL embutido, use leitura por caracteres com `fgetc` ou estratégia equivalente que conte bytes. Separe os quatro campos sem perder campos vazios. Valide antes de chamar `musica_criar(id,titulo,artista,duracao)`. Insira com `lse_inserir_fim` para preservar a ordem. Se a inserção falhar, destrua a música ainda não inserida. Em qualquer erro, feche o arquivo e destrua a lista parcial com `musica_destruir`. Verifique `ferror` e `fclose`. Não altere a biblioteca em uso durante a leitura.

## Integração e propriedade
A aplicação deve carregar uma nova biblioteca antes de substituir a antiga. Se a carga falhar, preserve biblioteca e player antigos. Se tiver sucesso, destrua o player antigo antes de liberar suas músicas; crie um player vazio para a nova sessão (prepare-o antes de descartar o antigo, caso a criação falhe). Ao sair, salve a biblioteca e trate erros; destrua o player antes da biblioteca. Demonstre em programa separado ou menu existente. Não é necessário modificar player.h.

## Atividades
| Tempo | Atividade |
|---|---|
| 10 min | Revisão de propriedade e representação textual |
| 15 min | Formato, contratos e casos inválidos |
| 25 min | Implementar salvar |
| 30 min | Implementar carregar e limpeza em erro |
| 15 min | Testes, regressão e demonstração |
| 5 min | Documentação e commit |

## Aceitação
Execute `make test_m10` e `make test_missoes`. Demonstre salvar, encerrar e carregar em outra execução. Registre complexidade O(n) para n músicas de tamanho limitado, com inserção no fim O(1) da M08; memória auxiliar O(1) além da lista carregada. Atualize README e docs/arquitetura.md, contratos.md, diario-de-bordo.md e relatorio-testes.md. Acrescente um teste próprio. Explique limpeza em falha e limites do formato. Os testes não injetam falhas de alocação ou de escrita tardia. Próxima missão: M11, 07/12, integração e testes finais.
