#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "musica.h"
#include "lse.h"
#include "player.h"
#include "persistencia.h"
#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif
static const t_musica dados[]={{1,"A","Artista A",10},{2,"B","Artista B",20},{3,"C","Artista C",30}};
static int pos;
static void conferir(void *v){
    const t_musica *m=v; assert(m && pos<3);
    assert(m->id==dados[pos].id && m->duracao==dados[pos].duracao);
    assert(strcmp(m->titulo,dados[pos].titulo)==0);
    assert(strcmp(m->artista,dados[pos].artista)==0); ++pos;
}
int main(void){
    const char *arq="build/m11_integracao.txt";
    t_lse *l=lse_criar(); assert(l);
    t_musica *m[3];
    for(int i=0;i<3;i++){
        m[i]=musica_criar(dados[i].id,dados[i].titulo,dados[i].artista,dados[i].duracao);
        assert(m[i] && lse_inserir_fim(l,m[i]));
    }
    t_player *p=player_criar(); assert(p && !player_atual(p));
    assert(player_reproduzir(p,m[0]));
    assert(player_enfileirar(p,m[1]) && player_enfileirar(p,m[2]));
    assert(player_proxima(p)==m[1]);
    assert(player_proximo(p) && player_atual(p)==m[1]);
    assert(player_anterior(p) && player_atual(p)==m[0]);
    assert(player_proxima(p)==m[2]);
    assert(player_avancar(p) && player_atual(p)==m[1]);
    assert(player_anterior(p) && player_atual(p)==m[0]);
    assert(player_proximo(p) && player_atual(p)==m[2]);
    assert(!player_avancar(p) && !player_proximo(p));
    assert(!player_proxima(p) && player_atual(p)==m[2]);
    assert(biblioteca_salvar(l,arq));
    player_destruir(p); pos=0; lse_percorrer(l,conferir); assert(pos==3);
    lse_destruir(l,musica_destruir);
    l=biblioteca_carregar(arq); assert(l && lse_tamanho(l)==3);
    pos=0; lse_percorrer(l,conferir); assert(pos==3);
    p=player_criar(); assert(p && !player_atual(p) && !player_proxima(p));
    assert(!player_anterior(p) && !player_avancar(p));
    assert(player_reproduzir(p,lse_primeiro(l)));
    player_destruir(p); lse_destruir(l,musica_destruir);
    assert(remove(arq)==0); puts("M11: integracao aprovada"); return 0;
}
