#include <assert.h>
#include <stdio.h>
#include "player.h"
static void integracao(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3};
    t_player *p=player_criar(); assert(p);
    assert(player_proxima(p)==NULL && player_proximo(p)==0);
    assert(player_reproduzir(p,&a)==1);
    assert(player_enfileirar(p,&b)==1 && player_enfileirar(p,&c)==1);
    assert(player_atual(p)==&a && player_proxima(p)==&b);
    assert(player_proxima(p)==&b);
    assert(player_proximo(p)==1 && player_atual(p)==&b);
    assert(player_proxima(p)==&c);
    assert(player_anterior(p)==1 && player_atual(p)==&a);
    assert(player_proxima(p)==&c);
    assert(player_avancar(p)==1 && player_atual(p)==&b);
    assert(player_proxima(p)==&c);
    assert(player_anterior(p)==1 && player_atual(p)==&a);
    assert(player_proximo(p)==1 && player_atual(p)==&c);
    assert(player_avancar(p)==0 && player_proximo(p)==0);
    assert(player_anterior(p)==1 && player_atual(p)==&a);
    player_destruir(p);
    assert(a.id==1 && b.id==2 && c.id==3);
}
static void limites(void) {
    t_musica a={.id=1}, b={.id=2};
    assert(player_enfileirar(NULL,&a)==0);
    assert(player_proxima(NULL)==NULL && player_proximo(NULL)==0);
    t_player *p=player_criar(), *q=player_criar(); assert(p && q);
    assert(player_enfileirar(p,NULL)==0);
    assert(player_enfileirar(p,&a)==1 && player_enfileirar(p,&a)==1);
    assert(player_enfileirar(q,&b)==1);
    assert(player_atual(p)==NULL);
    assert(player_proximo(p)==1 && player_atual(p)==&a);
    assert(player_proxima(p)==&a);
    assert(player_proximo(p)==1 && player_proxima(p)==NULL);
    assert(player_anterior(p)==0);
    assert(player_enfileirar(p,&b)==1);
    assert(player_reproduzir(p,&b)==1 && player_proxima(p)==&b);
    assert(player_anterior(p)==1 && player_atual(p)==&a);
    assert(player_enfileirar(p,&a)==1);
    assert(player_proximo(p)==1 && player_atual(p)==&b);
    assert(player_proxima(p)==&a);
    player_destruir(p);
    assert(player_proxima(q)==&b && player_atual(q)==NULL);
    player_destruir(q);
}
int main(void) { integracao(); limites(); puts("M09: testes aprovados."); return 0; }
