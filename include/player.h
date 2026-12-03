#ifndef PLAYER_H
#define PLAYER_H

#include "musica.h"

/* M07: controlador de navegação (histórico e avanço) com representação opaca. */
typedef struct player t_player;

t_player *player_criar(void);
int player_reproduzir(t_player *p, t_musica *m);
int player_anterior(t_player *p);
int player_avancar(t_player *p);
t_musica *player_atual(const t_player *p);
void player_destruir(t_player *p);

// M09
int player_enfileirar(t_player *p, t_musica *m);
t_musica *player_proxima(const t_player *p);
int player_proximo(t_player *p);

#endif
