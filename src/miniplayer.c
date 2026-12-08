#include "miniplayer.h"
#include <errno.h>
#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "player.h"

#define TAM_ENTRADA 256 /* uma linha de comando tem no maximo 254 caracteres */

/* Estado da sessao. A biblioteca possui as musicas; o player so as referencia. */
struct miniplayer
{
    t_lse *biblioteca;
    t_player *player;
};

void miniplayer_exibir_apresentacao(void)
{
    puts("MiniPlayer — projeto progressivo ICC002");
    puts("Reprodução simulada, controlada por comandos no terminal.");
}

t_miniplayer *miniplayer_criar(void)
{
    t_miniplayer *app = malloc(sizeof *app);
    if (app == NULL)
    {
        return NULL;
    }
    app->biblioteca = lse_criar();
    app->player = player_criar();
    if (app->biblioteca == NULL || app->player == NULL)
    {
        if (app->player != NULL)
        {
            player_destruir(app->player);
        }
        if (app->biblioteca != NULL)
        {
            lse_destruir(app->biblioteca, musica_destruir);
        }
        free(app);
        return NULL;
    }
    return app;
}

void miniplayer_destruir(t_miniplayer *app)
{
    if (app == NULL)
    {
        return;
    }
    player_destruir(app->player);                   /* primeiro o player (so referencias) */
    lse_destruir(app->biblioteca, musica_destruir); /* depois a biblioteca (dona das musicas) */
    free(app);
}

/* ----------------------------- Comandos gerais ----------------------------- */

typedef int (*t_comando)(t_miniplayer *app, const char *args);

static int cmd_ajuda(t_miniplayer *app, const char *args);

static int cmd_sair(t_miniplayer *app, const char *args)
{
    (void)app;
    if (*args != '\0')
    {
        puts("uso: sair");
        return MP_ERRO;
    }
    puts("Encerrando.");
    return MP_SAIR;
}


/* Converte um inteiro decimal: sinal opcional e digitos, sem espacos, consumido por
   inteiro e dentro do intervalo de int. Devolve 1 e grava em *saida; 0 se invalido. */
static int ler_inteiro(const char *s, int *saida)
{
    const char *p = s;
    if (*p == '+' || *p == '-')
    {
        p++;
    }
    if (!isdigit((unsigned char)*p))
    {
        return 0;
    }
    char *fim;
    errno = 0;
    long v = strtol(s, &fim, 10);
    if (errno == ERANGE || *fim != '\0' || v < INT_MIN || v > INT_MAX)
    {
        return 0;
    }
    *saida = (int)v;
    return 1;
}

/* Remove espacos do inicio e do fim (altera o proprio buffer) e devolve o novo inicio. */
static char *aparar(char *s)
{
    while (isspace((unsigned char)*s))
    {
        s++;
    }
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1]))
    {
        s[--n] = '\0';
    }
    return s;
}

/* Comparador de lse_buscar: 0 quando a musica tem o id procurado. */
static int comparar_id(const void *carga, const void *chave)
{
    const t_musica *m = carga;
    const int *id = chave;
    return m->id == *id ? 0 : 1;
}

/* Primeira musica da biblioteca com esse id (NULL se nao houver). Regra para ids repetidos
   (que so podem vir de um arquivo carregado): os comandos por id usam a PRIMEIRA ocorrencia. */
static t_musica *buscar_por_id(const t_miniplayer *app, int id)
{
    return lse_buscar(app->biblioteca, &id, comparar_id);
}

/* Titulo ou artista: 1 a 79 bytes, sem quebra de linha (o ';' ja foi usado como separador).
   Em erro, escreve a mensagem e devolve 0. */
static int texto_valido(const char *nome, const char *s)
{
    size_t n = strlen(s);
    if (n == 0)
    {
        printf("erro: %s vazio.\n", nome);
        return 0;
    }
    if (n > 79)
    {
        printf("erro: %s muito longo (%zu bytes; máximo 79).\n", nome, n);
        return 0;
    }
    if (strchr(s, '\r') != NULL || strchr(s, '\n') != NULL)
    {
        printf("erro: %s não pode conter quebra de linha.\n", nome);
        return 0;
    }
    return 1;
}

/* cadastrar id;titulo;artista;duracao  (as mesmas regras do formato do arquivo da M10) */
static int cmd_cadastrar(t_miniplayer *app, const char *args)
{
    if (*args == '\0')
    {
        puts("uso: cadastrar id;título;artista;duração");
        return MP_ERRO;
    }
    char copia[TAM_ENTRADA];
    if (strlen(args) >= sizeof copia)
    {
        puts("erro: entrada longa demais.");
        return MP_ERRO;
    }
    strcpy(copia, args);

    /* separa exatamente 4 campos pelo ';' */
    char *campo[4];
    char *atual = copia;
    for (int k = 0; k < 4; k++)
    {
        campo[k] = atual;
        if (k < 3)
        {
            char *sep = strchr(atual, ';');
            if (sep == NULL)
            {
                puts("erro: faltam campos. Use: cadastrar id;título;artista;duração");
                return MP_ERRO;
            }
            *sep = '\0';
            atual = sep + 1;
        }
    }
    if (strchr(campo[3], ';') != NULL)
    {
        puts("erro: campos demais. Use: cadastrar id;título;artista;duração");
        return MP_ERRO;
    }
    for (int k = 0; k < 4; k++)
    {
        campo[k] = aparar(campo[k]);
    }

    int id;
    int duracao;
    if (!ler_inteiro(campo[0], &id))
    {
        printf("erro: id inválido '%s' (use um inteiro decimal).\n", campo[0]);
        return MP_ERRO;
    }
    if (!texto_valido("título", campo[1]) || !texto_valido("artista", campo[2]))
    {
        return MP_ERRO;
    }
    if (!ler_inteiro(campo[3], &duracao) || duracao < 0)
    {
        printf("erro: duração inválida '%s' (use um inteiro, em segundos, maior ou igual a 0).\n", campo[3]);
        return MP_ERRO;
    }
    if (buscar_por_id(app, id) != NULL)
    {
        printf("erro: já existe uma música com id %d. Nada foi cadastrado.\n", id);
        return MP_ERRO;
    }

    t_musica *m = musica_criar(id, campo[1], campo[2], duracao);
    if (m == NULL)
    {
        puts("erro: memória insuficiente. Nada foi cadastrado.");
        return MP_ERRO;
    }
    if (!lse_inserir_fim(app->biblioteca, m))
    {
        musica_destruir(m); /* ainda nao pertence a biblioteca */
        puts("erro: memória insuficiente. Nada foi cadastrado.");
        return MP_ERRO;
    }
    printf("Cadastrada: [id %d] %s - %s (%d s). A biblioteca tem %d música(s).\n", m->id, m->titulo,
           m->artista, m->duracao, lse_tamanho(app->biblioteca));
    return MP_OK;
}

/* Contexto privado e temporario dos percursos (o callback de lse_percorrer recebe so a carga). */
static int ctx_pos;      /* posicao (1, 2, ...) da musica sendo visitada */
static int ctx_chave;    /* id procurado por "localizar" */
static int ctx_achadas;  /* quantas musicas tem o id procurado */
static int ctx_primeira; /* posicao da primeira ocorrencia */

static void imprimir_linha(void *carga)
{
    const t_musica *m = carga;
    printf("  %2d. [id %d] %s - %s (%d s)\n", ++ctx_pos, m->id, m->titulo, m->artista, m->duracao);
}

static void imprimir_se_id(void *carga)
{
    const t_musica *m = carga;
    ctx_pos++;
    if (m->id == ctx_chave)
    {
        ctx_achadas++;
        if (ctx_achadas == 1)
        {
            ctx_primeira = ctx_pos;
        }
        printf("  %2d. [id %d] %s - %s (%d s)\n", ctx_pos, m->id, m->titulo, m->artista, m->duracao);
    }
}

/* listar: mostra a biblioteca na ordem, com a posicao de cada musica */
static int cmd_listar(t_miniplayer *app, const char *args)
{
    if (*args != '\0')
    {
        puts("uso: listar");
        return MP_ERRO;
    }
    int n = lse_tamanho(app->biblioteca);
    if (n == 0)
    {
        puts("Biblioteca vazia. Use 'cadastrar' para adicionar músicas.");
        return MP_OK;
    }
    printf("Biblioteca (%d música%s):\n", n, n == 1 ? "" : "s");
    ctx_pos = 0;
    lse_percorrer(app->biblioteca, imprimir_linha);
    return MP_OK;
}

/* localizar <id>: mostra TODAS as musicas com esse id e a posicao de cada uma */
static int cmd_localizar(t_miniplayer *app, const char *args)
{
    if (*args == '\0')
    {
        puts("uso: localizar <id>");
        return MP_ERRO;
    }
    char copia[TAM_ENTRADA];
    if (strlen(args) >= sizeof copia)
    {
        puts("erro: entrada longa demais.");
        return MP_ERRO;
    }
    strcpy(copia, args);
    char *texto = aparar(copia);
    int id;
    if (!ler_inteiro(texto, &id))
    {
        printf("erro: id inválido '%s' (use um inteiro decimal).\n", texto);
        return MP_ERRO;
    }
    ctx_chave = id;
    ctx_pos = 0;
    ctx_achadas = 0;
    ctx_primeira = 0;
    lse_percorrer(app->biblioteca, imprimir_se_id);
    if (ctx_achadas == 0)
    {
        printf("Nenhuma música com id %d.\n", id);
        return MP_ERRO;
    }
    if (ctx_achadas > 1)
    {
        printf("atenção: o id %d aparece %d vezes; os comandos por id usam a primeira (posição %d).\n", id,
               ctx_achadas, ctx_primeira);
    }
    return MP_OK;
}
/* ------------------------ Comandos do player (Romário) ------------------------ */

/* ---------------------- Comandos de arquivo (Romário) ---------------------- */

/* Tabela de comandos: o nome, a sintaxe e a descricao alimentam o comando "ajuda". */
static const struct
{
    const char *nome;
    const char *uso;
    const char *descricao;
    t_comando executar;
} comandos[] = {
    {"cadastrar", "cadastrar id;titulo;artista;duracao", "cadastra uma música", cmd_cadastrar},
    {"listar", "listar", "mostra a biblioteca", cmd_listar},
    {"localizar", "localizar <id>", "mostra as músicas com esse id", cmd_localizar},
    /* Player (Romário) */
    /* Arquivo (Romário) */
    {"ajuda", "ajuda", "mostra os comandos", cmd_ajuda},
    {"sair", "sair", "encerra o programa", cmd_sair},
};

static const size_t qtd_comandos = sizeof comandos / sizeof *comandos;

static int cmd_ajuda(t_miniplayer *app, const char *args)
{
    (void)app;
    if (*args != '\0')
    {
        puts("uso: ajuda");
        return MP_ERRO;
    }
    puts("Comandos:");
    for (size_t i = 0; i < qtd_comandos; i++)
    {
        printf("  %-40s %s\n", comandos[i].uso, comandos[i].descricao);
    }
    return MP_OK;
}

/* Separa a primeira palavra (o comando) do resto da linha (os argumentos) e despacha. */
int miniplayer_comando(t_miniplayer *app, const char *linha)
{
    if (app == NULL || linha == NULL)
    {
        return MP_ERRO;
    }
    while (isspace((unsigned char)*linha))
    {
        linha++;
    }
    if (*linha == '\0')
    {
        return MP_OK; /* linha vazia: nada a fazer */
    }
    size_t n = 0;
    while (linha[n] != '\0' && !isspace((unsigned char)linha[n]))
    {
        n++;
    }
    const char *args = linha + n;
    while (isspace((unsigned char)*args))
    {
        args++;
    }
    for (size_t i = 0; i < qtd_comandos; i++)
    {
        if (strlen(comandos[i].nome) == n && strncmp(linha, comandos[i].nome, n) == 0)
        {
            return comandos[i].executar(app, args);
        }
    }
    printf("erro: comando desconhecido '%.*s'. Digite 'ajuda'.\n", (int)n, linha);
    return MP_ERRO;
}

/* Le uma linha de stdin sem o LF/CR final. Devolve 1 se leu, 0 no fim da entrada e -1
   se a linha nao coube no buffer (o resto da linha e descartado). */
static int ler_entrada(char *buf, size_t capacidade)
{
    if (fgets(buf, (int)capacidade, stdin) == NULL)
    {
        return 0;
    }
    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n')
    {
        buf[--n] = '\0';
        if (n > 0 && buf[n - 1] == '\r')
        {
            buf[--n] = '\0';
        }
        return 1;
    }
    if (feof(stdin))
    {
        return 1; /* ultima linha sem quebra */
    }
    int c;
    while ((c = getchar()) != EOF && c != '\n')
    {
    }
    return -1;
}

void miniplayer_executar(t_miniplayer *app)
{
    if (app == NULL)
    {
        return;
    }
    char linha[TAM_ENTRADA];
    puts("Digite 'ajuda' para ver os comandos.");
    for (;;)
    {
        fputs("miniplayer> ", stdout);
        fflush(stdout);
        int r = ler_entrada(linha, sizeof linha);
        if (r == 0)
        {
            putchar('\n'); /* fim da entrada: encerra como o "sair" */
            break;
        }
        if (r < 0)
        {
            puts("erro: linha longa demais (máximo 254 caracteres).");
            continue;
        }
        if (miniplayer_comando(app, linha) == MP_SAIR)
        {
            break;
        }
    }
}