#ifndef MINIPLAYER_H
#define MINIPLAYER_H

/* M11: aplicacao de terminal do MiniPlayer (reproducao simulada).
   A biblioteca (uma LSE) possui as musicas; o player so guarda referencias. */
typedef struct miniplayer t_miniplayer;

/* Resultado de um comando: o laco principal so encerra com MP_SAIR. */
enum { MP_ERRO = 0, MP_OK = 1, MP_SAIR = 2 };

void miniplayer_exibir_apresentacao(void);

/* Cria uma sessao vazia (biblioteca e player vazios). Devolve NULL em falha de alocacao. */
t_miniplayer *miniplayer_criar(void);

/* Destroi o player ANTES da biblioteca (que libera as musicas). Aceita NULL. */
void miniplayer_destruir(t_miniplayer *app);

/* Executa uma linha de comando. Devolve MP_OK, MP_ERRO (mensagem ja impressa, sessao
   intacta) ou MP_SAIR. Linha vazia e ignorada. */
int miniplayer_comando(t_miniplayer *app, const char *linha);

/* Laco do terminal: le comandos de stdin ate "sair" ou fim da entrada. */
void miniplayer_executar(t_miniplayer *app);

#endif