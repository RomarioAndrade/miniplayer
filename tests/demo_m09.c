/* Demonstração da M09: a biblioteca (uma LSE) é dona das músicas; o player só
 * guarda referências. Compile com musica.c, lse.c, pilha.c, fila.c e player.c. */
#include <stdio.h>
#include "musica.h"
#include "lse.h"
#include "player.h"

/* Mostra o resultado da ação e o estado do player (atual e próxima da fila). */
static void mostrar(const char *acao, int resultado, const t_player *p)
{
    printf("\n> %s -> retorno %d\n", acao, resultado);
    printf("  atual:   ");
    if (player_atual(p) == NULL) { puts("(nenhuma)"); } else { musica_imprimir(player_atual(p)); }
    printf("  proxima: ");
    if (player_proxima(p) == NULL) { puts("(fila vazia)"); } else { musica_imprimir(player_proxima(p)); }
}

int main(void)
{
    /* A biblioteca é uma LSE que possui as músicas. */
    t_lse *biblioteca = lse_criar();
    t_player *p = player_criar();
    if (biblioteca == NULL || p == NULL) { return 1; }

    t_musica *a = musica_criar(1, "Musica A", "Artista 1", 180);
    t_musica *b = musica_criar(2, "Musica B", "Artista 2", 200);
    t_musica *c = musica_criar(3, "Musica C", "Artista 3", 220);
    if (a == NULL || b == NULL || c == NULL) { return 1; }
    lse_inserir_fim(biblioteca, a);
    lse_inserir_fim(biblioteca, b);
    lse_inserir_fim(biblioteca, c);

    puts("Biblioteca:");
    lse_percorrer(biblioteca, musica_imprimir);

    /* O player recebe referências às músicas da biblioteca (mesmo roteiro do enunciado). */
    mostrar("reproduzir A", player_reproduzir(p, a), p);
    mostrar("enfileirar B", player_enfileirar(p, b), p);
    mostrar("enfileirar C", player_enfileirar(p, c), p);
    mostrar("proximo", player_proximo(p), p);
    mostrar("anterior", player_anterior(p), p);
    mostrar("proximo", player_proximo(p), p);
    mostrar("avancar (esperado 0: avancar no historico nao consome a fila)", player_avancar(p), p);

    /* O player libera só as suas estruturas; a biblioteca libera as músicas. */
    player_destruir(p);
    lse_destruir(biblioteca, musica_destruir);
    puts("\nFim: player e biblioteca destruidos.");
    return 0;
}