/* Teste próprio da M07: simula falhas de alocação do player usando uma pilha falsa
 * (dublê). Compile só com src/player.c (sem src/pilha.c nem src/lse.c). */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "player.h"
#include "pilha.h"

/* ---- pilha falsa: vetor simples, com falhas programáveis ---- */
struct pilha { void *itens[16]; int n; };
static int criadas, destruidas;
static int falhar_criar_na;      /* falha na N-ésima chamada de pilha_criar (0 = nunca) */
static int chamadas_criar;
static int falhar_empilhar;      /* 1 = o próximo pilha_empilhar falha */

t_pilha *pilha_criar(void) {
    if (falhar_criar_na != 0 && ++chamadas_criar == falhar_criar_na) return NULL;
    t_pilha *s = malloc(sizeof *s); assert(s); s->n = 0; criadas++; return s;
}
int pilha_empilhar(t_pilha *s, void *c) {
    if (s == NULL || falhar_empilhar) { falhar_empilhar = 0; return 0; }
    assert(s->n < 16); s->itens[s->n++] = c; return 1;
}
void *pilha_desempilhar(t_pilha *s) { return (s && s->n > 0) ? s->itens[--s->n] : NULL; }
void *pilha_topo(const t_pilha *s) { return (s && s->n > 0) ? s->itens[s->n - 1] : NULL; }
void pilha_destruir(t_pilha *s, void (*d)(void *)) { (void)d; if (s) { destruidas++; free(s); } }

static void zerar(void) { criadas = destruidas = chamadas_criar = 0; falhar_criar_na = 0; falhar_empilhar = 0; }

static void falha_ao_criar(void) {
    for (int n = 1; n <= 2; n++) {           /* falha na 1ª ou na 2ª pilha */
        zerar(); falhar_criar_na = n;
        assert(player_criar() == NULL);
        assert(criadas == destruidas);       /* nada ficou alocado */
    }
    zerar();
    t_player *p = player_criar(); assert(p);
    player_destruir(p);
    assert(criadas == 2 && destruidas == 2);
}

static void falha_ao_reproduzir(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3};
    zerar(); t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p,&a) == 1);
    assert(player_reproduzir(p,&b) == 1);    /* histórico: A; atual: B */
    assert(player_anterior(p) == 1);         /* atual: A; avanço: B */
    falhar_empilhar = 1;
    assert(player_reproduzir(p,&c) == 0);    /* empilhar A no histórico falha */
    assert(player_atual(p) == &a);           /* atual intacto */
    assert(player_avancar(p) == 1 && player_atual(p) == &b);  /* avanço intacto */
    player_destruir(p);
}

static void falha_ao_navegar(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3};
    zerar(); t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p,&a) == 1);
    assert(player_reproduzir(p,&b) == 1);
    assert(player_reproduzir(p,&c) == 1);    /* histórico: A,B; atual: C */

    falhar_empilhar = 1;
    assert(player_anterior(p) == 0);         /* empilhar C no avanço falha */
    assert(player_atual(p) == &c);           /* nada mudou */
    assert(player_anterior(p) == 1 && player_atual(p) == &b);   /* histórico intacto */
    assert(player_anterior(p) == 1 && player_atual(p) == &a);

    falhar_empilhar = 1;
    assert(player_avancar(p) == 0);          /* empilhar A no histórico falha */
    assert(player_atual(p) == &a);
    assert(player_avancar(p) == 1 && player_atual(p) == &b);    /* avanço intacto */
    assert(player_avancar(p) == 1 && player_atual(p) == &c);
    player_destruir(p);
}

int main(void) {
    falha_ao_criar(); falha_ao_reproduzir(); falha_ao_navegar();
    puts("test_player_falha: OK"); return 0;
}