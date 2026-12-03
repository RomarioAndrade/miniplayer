# MiniPlayer — M09: Integração da fila de reprodução

ICC002 | 02/12/2026 | Duplas | 100 minutos

## Desafio
Integre a fila FIFO da M08 ao controlador `player` da M07. A biblioteca continua sendo proprietária das músicas; o controlador recebe referências válidas, obtidas pela aplicação na biblioteca. Não implemente persistência nem exclusão de músicas nesta missão.

## Interface incremental
Preserve todas as operações da M07 em `include/player.h`. Acrescente:

```c
int player_enfileirar(t_player *p, t_musica *m);
t_musica *player_proxima(const t_player *p);
int player_proximo(t_player *p);
```

Em `src/player.c`, acrescente `t_fila *fila` à representação privada. Use somente as interfaces públicas de pilha e fila. Atualize criação e destruição para incluir a fila; em falha de criação, libere todos os recursos já alocados. Preserve `miniplayer_exibir_apresentacao` e os módulos anteriores.

## Contratos
- `player_enfileirar`: acrescenta uma referência não nula ao final; retorna 1 no sucesso e 0 em erro. Não muda a música atual nem as pilhas. Duplicatas são permitidas.
- `player_proxima`: consulta a frente da fila sem retirar; retorna NULL se vazia ou controlador inválido.
- `player_proximo`: reproduz a frente da fila e retira exatamente uma entrada; retorna 1 no sucesso. Fila vazia ou controlador NULL retorna 0 sem alteração. Se a reprodução falhar, preserve a fila e o estado anterior. Consulte antes de retirar.
- `player_proximo` segue o contrato de `player_reproduzir` da M07: se a referência já for a atual, consome uma entrada da fila sem mudar histórico ou avanço. Se for diferente, a reprodução invalida o avanço. A primeira reprodução não empilha NULL.
- `player_anterior` e `player_avancar` continuam navegando pelas pilhas, sem consumir a fila. Seleção direta por `player_reproduzir` também não consome a fila.
- `player_destruir` libera estruturas, nunca as músicas. Não exclua músicas referenciadas. A fila e as pilhas não armazenam NULL.

## Simulação
Histórico e avanço: base → topo; fila: frente → fim.

| Ação | Histórico | Atual | Avanço | Fila |
|---|---|---|---|---|
| Reproduzir A | — | A | — | — |
| Enfileirar B, C | — | A | — | B,C |
| Próximo | A | B | — | C |
| Anterior | — | A | B | C |
| Próximo | A | C | — | — |
| Avançar | A | C | — | — |

A última operação falha sem alterar o estado. Avançar no histórico não é o mesmo que consumir a fila.

## Complexidade
Enfileirar e consultar próxima: O(1), assumindo a otimização M08. Próximo: O(k+1), com k entradas no avanço a limpar quando a música muda. Anterior/avançar: O(1). Destruir: O(h+a+q), com h histórico, a avanço, q fila (mais custo constante). Custos assumem alocação constante.

## Aceitação
Execute `make test_m09` e `make test_missoes`. Preserve contratos anteriores, referências emprestadas e encapsulamento. Registre resultados em docs/arquitetura.md, contratos.md, diario-de-bordo.md e relatorio-testes.md. Testes não simulam falha de alocação: explique como a ordem das operações preserva o estado. Entregue commit e demonstração. Próxima missão: persistência em arquivos.
