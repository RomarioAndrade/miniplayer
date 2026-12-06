/* Teste proprio da M10 (etapa B): biblioteca_carregar.
 * Compile com src/persistencia.c, src/lse.c e src/musica.c; use o diretorio build/. */
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "musica.h"
#include "lse.h"
#include "persistencia.h"

#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif

#define ARQ "build/carregar_teste.txt"

/* Grava n bytes exatos (permite NUL embutido). */
static void escrever_bytes(const char *dados, size_t n)
{
    FILE *f = fopen(ARQ, "wb");
    assert(f != NULL);
    assert(fwrite(dados, 1, n, f) == n);
    assert(fclose(f) == 0);
}

static void escrever(const char *texto)
{
    escrever_bytes(texto, strlen(texto));
}

/* Conferencia sequencial via lse_percorrer. */
static const t_musica *esperado;
static int qtd_esperada;
static int pos;

static void conferir(void *carga)
{
    const t_musica *m = carga;
    assert(m != NULL && pos < qtd_esperada);
    assert(m->id == esperado[pos].id);
    assert(m->duracao == esperado[pos].duracao);
    assert(strcmp(m->titulo, esperado[pos].titulo) == 0);
    assert(strcmp(m->artista, esperado[pos].artista) == 0);
    pos++;
}

/* Carrega ARQ e confere se a lista tem exatamente as musicas esperadas, na ordem. */
static void carregar_e_conferir(const t_musica *ms, int n)
{
    t_lse *l = biblioteca_carregar(ARQ);
    assert(l != NULL);
    assert(lse_tamanho(l) == n);
    esperado = ms;
    qtd_esperada = n;
    pos = 0;
    lse_percorrer(l, conferir);
    assert(pos == n);
    lse_destruir(l, musica_destruir);
}

static void arquivo_vazio(void)
{
    escrever("");
    carregar_e_conferir(NULL, 0);
}

static void ordem_duplicatas_e_quebras(void)
{
    const t_musica ms[] = {
        {1, "Aquarela", "Toquinho", 240},
        {2, "Asa Branca", "Luiz Gonzaga", 180},
        {1, "Aquarela", "Toquinho", 240},
    };
    /* LF */
    escrever("1;Aquarela;Toquinho;240\n2;Asa Branca;Luiz Gonzaga;180\n1;Aquarela;Toquinho;240\n");
    carregar_e_conferir(ms, 3);
    /* CRLF e ultima linha sem quebra */
    escrever("1;Aquarela;Toquinho;240\r\n2;Asa Branca;Luiz Gonzaga;180\r\n1;Aquarela;Toquinho;240");
    carregar_e_conferir(ms, 3);
}

static void numeros_nos_limites(void)
{
    const t_musica ms[] = {
        {INT_MIN, "Min", "A", INT_MAX},
        {-7, "Negativo", "A", 0},
        {5, "Mais", "A", 3}, /* sinal '+' e opcional e aceito */
    };
    char buf[256];
    snprintf(buf, sizeof buf, "%d;Min;A;%d\n-7;Negativo;A;0\n+5;Mais;A;+3\n", INT_MIN, INT_MAX);
    escrever(buf);
    carregar_e_conferir(ms, 3);
}

static void campo_de_79_bytes(void)
{
    t_musica m = {1, "", "", 1};
    memset(m.titulo, 't', 79);
    memset(m.artista, 'a', 79);
    char buf[256];
    snprintf(buf, sizeof buf, "1;%s;%s;1\n", m.titulo, m.artista);
    escrever(buf);
    carregar_e_conferir(&m, 1);
}

/* Ida e volta: o que salvar grava, carregar reconstroi igual. */
static void ida_e_volta(void)
{
    const t_musica ms[] = {{3, "Tres", "C", 30}, {-1, "Um", "A", 0}, {3, "Tres", "C", 30}};
    t_lse *l = lse_criar();
    assert(l != NULL);
    for (int j = 0; j < 3; j++)
    {
        t_musica *m = musica_criar(ms[j].id, ms[j].titulo, ms[j].artista, ms[j].duracao);
        assert(m != NULL && lse_inserir_fim(l, m) == 1);
    }
    assert(biblioteca_salvar(l, ARQ) == 1);
    lse_destruir(l, musica_destruir);
    carregar_e_conferir(ms, 3);
}

static void linhas_invalidas(void)
{
    const char *invalidos[] = {
        "\n",                            /* linha vazia */
        "\r\n",                          /* linha vazia em CRLF */
        "1;A;B;1\n\n2;C;D;2\n",          /* linha vazia no meio */
        "1;A;B;1\n\n",                   /* linha vazia no fim */
        ";A;B;1\n",                      /* id vazio */
        "1;;B;1\n",                      /* titulo vazio */
        "1;A;;1\n",                      /* artista vazio */
        "1;A;B;\n",                      /* duracao vazia */
        "1;A;B\n",                       /* campo faltando */
        "1\n",                           /* so um campo */
        "1;A;B;1;\n",                    /* campo extra vazio */
        "1;A;B;1;x\n",                   /* campo extra */
        " 1;A;B;1\n",                    /* espaco antes do numero */
        "1 ;A;B;1\n",                    /* espaco depois do numero */
        "1;A;B; 1\n",                    /* espaco na duracao */
        "1;A;B;1 \n",                    /* espaco no fim da duracao */
        "-;A;B;1\n",                     /* so o sinal */
        "+-1;A;B;1\n",                   /* sinal duplo */
        "0x10;A;B;1\n",                  /* hexadecimal */
        "1.5;A;B;1\n",                   /* nao inteiro */
        "1;A;B;-1\n",                    /* duracao negativa */
        "2147483648;A;B;1\n",            /* INT_MAX + 1 */
        "-2147483649;A;B;1\n",           /* INT_MIN - 1 */
        "1;A;B;99999999999999999999\n",  /* estoura long */
        "1;A\rB;C;1\n",                  /* CR no meio de um campo */
        "1;A;B;1\r\r\n",                 /* CR sobrando antes do CRLF */
        "1;A;B;1\n2;C;D;x\n",            /* segunda linha invalida: descarta a lista parcial */
    };
    for (size_t j = 0; j < sizeof invalidos / sizeof *invalidos; j++)
    {
        escrever(invalidos[j]);
        assert(biblioteca_carregar(ARQ) == NULL);
    }
}

static void campo_de_80_bytes(void)
{
    char titulo[81];
    memset(titulo, 't', 80);
    titulo[80] = '\0';
    char buf[256];
    snprintf(buf, sizeof buf, "1;%s;A;1\n", titulo); /* nao pode truncar para 79 */
    escrever(buf);
    assert(biblioteca_carregar(ARQ) == NULL);
}

static void linha_longa(void)
{
    char buf[400];
    memset(buf, '1', 300); /* numero gigante: excede o buffer antes de qualquer conversao */
    buf[300] = '\n';
    escrever_bytes(buf, 301);
    assert(biblioteca_carregar(ARQ) == NULL);
}

static void nul_embutido(void)
{
    const char com_nul_titulo[] = "1;A\0X;B;1\n";
    escrever_bytes(com_nul_titulo, sizeof com_nul_titulo - 1);
    assert(biblioteca_carregar(ARQ) == NULL);

    const char com_nul_fim[] = "1;A;B;1\0\n"; /* NUL logo apos a duracao */
    escrever_bytes(com_nul_fim, sizeof com_nul_fim - 1);
    assert(biblioteca_carregar(ARQ) == NULL);
}

static void argumentos_e_arquivos(void)
{
    assert(biblioteca_carregar(NULL) == NULL);
    assert(biblioteca_carregar("") == NULL);
    assert(biblioteca_carregar("build/pasta_que_nao_existe/arquivo.txt") == NULL);
    assert(biblioteca_carregar("build") == NULL); /* diretorio: fopen pode abrir, a leitura falha */
}

int main(void)
{
    arquivo_vazio();
    ordem_duplicatas_e_quebras();
    numeros_nos_limites();
    campo_de_79_bytes();
    ida_e_volta();
    linhas_invalidas();
    campo_de_80_bytes();
    linha_longa();
    nul_embutido();
    argumentos_e_arquivos();
    assert(remove(ARQ) == 0);
    assert(biblioteca_carregar(ARQ) == NULL); /* arquivo inexistente */
    puts("test_carregar: OK");
    return 0;
}
