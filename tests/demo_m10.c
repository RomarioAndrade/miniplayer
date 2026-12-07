/* Demonstracao da M10: persistencia da biblioteca em duas execucoes do mesmo programa.
 *   ./build/demo_m10 salvar    -> monta uma biblioteca, salva em arquivo e encerra
 *   ./build/demo_m10 carregar  -> em outra execucao, carrega o arquivo e substitui a biblioteca antiga
 * Compile com musica.c, lse.c, pilha.c, fila.c, player.c e persistencia.c. */
#include <stdio.h>
#include <string.h>
#include "musica.h"
#include "lse.h"
#include "player.h"
#include "persistencia.h"

#define ARQ "build/biblioteca_demo.txt"

/* Execucao 1: cria a biblioteca, toca uma musica, salva e encerra. */
static int executar_salvar(void)
{
    t_lse *biblioteca = lse_criar();
    t_player *p = player_criar();
    if (biblioteca == NULL || p == NULL)
    {
        return 1;
    }
    t_musica *a = musica_criar(1, "Aquarela", "Toquinho", 240);
    t_musica *b = musica_criar(2, "Asa Branca", "Luiz Gonzaga", 180);
    t_musica *c = musica_criar(3, "Garota de Ipanema", "Tom Jobim", 200);
    if (a == NULL || b == NULL || c == NULL)
    {
        return 1;
    }
    lse_inserir_fim(biblioteca, a);
    lse_inserir_fim(biblioteca, b);
    lse_inserir_fim(biblioteca, c);
    player_reproduzir(p, a); /* o player so referencia a musica da biblioteca */

    puts("Execucao 1: biblioteca criada:");
    lse_percorrer(biblioteca, musica_imprimir);

    int ok = biblioteca_salvar(biblioteca, ARQ);
    printf("biblioteca_salvar(\"%s\") -> %d\n", ARQ, ok);

    player_destruir(p);                        /* primeiro o player (so referencias) */
    lse_destruir(biblioteca, musica_destruir); /* depois a biblioteca (dona das musicas) */
    puts("Encerrando: player e biblioteca destruidos. A fila, o historico e a atual nao sao salvos.");
    return ok ? 0 : 1;
}

/* Troca a biblioteca e o player pelos novos, sem perder nada se a carga falhar. */
static int trocar_biblioteca(t_lse **biblioteca, t_player **p, const char *caminho)
{
    t_lse *nova = biblioteca_carregar(caminho);     /* 1) carrega a nova ANTES de mexer na antiga */
    if (nova == NULL)
    {
        return 0;                                   /* falhou: biblioteca e player antigos intactos */
    }
    t_player *novo_player = player_criar();         /* 2) prepara o player vazio antes de descartar o antigo */
    if (novo_player == NULL)
    {
        lse_destruir(nova, musica_destruir);
        return 0;
    }
    player_destruir(*p);                            /* 3) destroi o player antigo ANTES de liberar as musicas */
    lse_destruir(*biblioteca, musica_destruir);     /* 4) agora libera a biblioteca antiga */
    *biblioteca = nova;
    *p = novo_player;
    return 1;
}

/* Execucao 2: parte de outra biblioteca em memoria e carrega a que foi salva. */
static int executar_carregar(void)
{
    t_lse *biblioteca = lse_criar();
    t_player *p = player_criar();
    if (biblioteca == NULL || p == NULL)
    {
        return 1;
    }
    t_musica *antiga = musica_criar(99, "Musica antiga", "Artista antigo", 10);
    if (antiga == NULL || lse_inserir_fim(biblioteca, antiga) != 1)
    {
        return 1;
    }
    player_reproduzir(p, antiga);
    printf("Execucao 2: biblioteca antiga (%d musica):\n", lse_tamanho(biblioteca));
    lse_percorrer(biblioteca, musica_imprimir);

    int r = trocar_biblioteca(&biblioteca, &p, "build/arquivo_que_nao_existe.txt");
    printf("trocar com arquivo inexistente -> %d (esperado 0: a antiga foi preservada, %d musica)\n",
           r, lse_tamanho(biblioteca));

    r = trocar_biblioteca(&biblioteca, &p, ARQ);
    printf("trocar com \"%s\" -> %d\n", ARQ, r);
    printf("Biblioteca carregada (%d musicas):\n", lse_tamanho(biblioteca));
    lse_percorrer(biblioteca, musica_imprimir);
    printf("player novo: atual = %s\n", player_atual(p) == NULL ? "(nenhuma)" : "ERRO");

    int ok = biblioteca_salvar(biblioteca, ARQ);    /* ao sair, salva e trata o erro */
    printf("salvar ao sair -> %d\n", ok);
    player_destruir(p);
    lse_destruir(biblioteca, musica_destruir);
    puts("Encerrando: player destruido antes da biblioteca.");
    return (r && ok) ? 0 : 1;
}

int main(int argc, char **argv)
{
    if (argc == 2 && strcmp(argv[1], "salvar") == 0)
    {
        return executar_salvar();
    }
    if (argc == 2 && strcmp(argv[1], "carregar") == 0)
    {
        return executar_carregar();
    }
    puts("uso: demo_m10 salvar | demo_m10 carregar");
    return 2;
}