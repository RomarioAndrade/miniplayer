/* Teste proprio da M10 (etapa A): biblioteca_salvar. Nao depende de biblioteca_carregar.
 * Compile com src/persistencia.c, src/lse.c e src/musica.c; use o diretorio build/. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "musica.h"
#include "lse.h"
#include "persistencia.h"

#define ARQ "build/salvar_teste.txt"

/* Le o arquivo inteiro em buf (terminado em '\0') e devolve o numero de bytes; -1 se nao abrir. */
static long ler_arquivo(const char *caminho, char *buf, size_t cap)
{
    FILE *f = fopen(caminho, "rb");
    if (f == NULL)
    {
        return -1;
    }
    size_t n = fread(buf, 1, cap - 1, f);
    fclose(f);
    buf[n] = '\0';
    return (long)n;
}

static void escrever(const char *texto)
{
    FILE *f = fopen(ARQ, "wb");
    assert(f != NULL);
    assert(fputs(texto, f) >= 0);
    assert(fclose(f) == 0);
}

static void inserir(t_lse *l, int id, const char *titulo, const char *artista, int duracao)
{
    t_musica *m = musica_criar(id, titulo, artista, duracao);
    assert(m != NULL && lse_inserir_fim(l, m) == 1);
}

static void biblioteca_vazia(void)
{
    char buf[512];
    t_lse *l = lse_criar();
    assert(l != NULL);
    escrever("lixo antigo\n");
    assert(biblioteca_salvar(l, ARQ) == 1);
    assert(ler_arquivo(ARQ, buf, sizeof buf) == 0); /* arquivo de zero bytes */
    lse_destruir(l, musica_destruir);
}

static void ordem_formato_e_duplicatas(void)
{
    char buf[512];
    t_lse *l = lse_criar();
    assert(l != NULL);
    inserir(l, 1, "Aquarela", "Toquinho", 240);
    inserir(l, 2, "Asa Branca", "Luiz Gonzaga", 180);
    inserir(l, 1, "Aquarela", "Toquinho", 240); /* duplicata preservada */
    inserir(l, -7, "Id negativo", "Artista", 0); /* id negativo e duracao 0 sao validos */
    assert(biblioteca_salvar(l, ARQ) == 1);
    assert(ler_arquivo(ARQ, buf, sizeof buf) > 0);
    assert(strcmp(buf,
                  "1;Aquarela;Toquinho;240\n"
                  "2;Asa Branca;Luiz Gonzaga;180\n"
                  "1;Aquarela;Toquinho;240\n"
                  "-7;Id negativo;Artista;0\n") == 0);
    assert(lse_tamanho(l) == 4); /* a lista nao foi alterada */
    lse_destruir(l, musica_destruir);
}

static void sobrescreve_arquivo_existente(void)
{
    char buf[512];
    t_lse *l = lse_criar();
    assert(l != NULL);
    inserir(l, 5, "Unica", "Artista", 10);
    escrever("1;Antigo;Antigo;1\n2;Antigo;Antigo;2\n");
    assert(biblioteca_salvar(l, ARQ) == 1);
    assert(ler_arquivo(ARQ, buf, sizeof buf) > 0);
    assert(strcmp(buf, "5;Unica;Artista;10\n") == 0);
    lse_destruir(l, musica_destruir);
}

/* Registro invalido: retorna 0 e NAO toca no arquivo existente (valida antes de abrir com "w"). */
static void registro_invalido_preserva_arquivo(void)
{
    char buf[512];
    const char *titulos_ruins[] = {"A;B", "", "linha\nquebrada", "cr\rcarro"};
    for (size_t j = 0; j < sizeof titulos_ruins / sizeof *titulos_ruins; j++)
    {
        t_lse *l = lse_criar();
        assert(l != NULL);
        inserir(l, 1, "Valida", "Artista", 1);
        t_musica *ruim = musica_criar(2, "X", "Y", 1);
        assert(ruim != NULL);
        strcpy(ruim->titulo, titulos_ruins[j]);
        assert(lse_inserir_fim(l, ruim) == 1);
        escrever("preservar\n");
        assert(biblioteca_salvar(l, ARQ) == 0);
        assert(ler_arquivo(ARQ, buf, sizeof buf) > 0);
        assert(strcmp(buf, "preservar\n") == 0);
        lse_destruir(l, musica_destruir);
    }

    /* artista vazio, duracao negativa e titulo sem '\0' (80 bytes) tambem sao invalidos */
    t_musica ms[3] = {{1, "T", "", 1}, {2, "T", "A", -1}, {3, "", "A", 1}};
    memset(ms[2].titulo, 'a', sizeof ms[2].titulo);
    for (int j = 0; j < 3; j++)
    {
        t_lse *l = lse_criar();
        assert(l != NULL && lse_inserir_fim(l, &ms[j]) == 1);
        escrever("preservar\n");
        assert(biblioteca_salvar(l, ARQ) == 0);
        assert(ler_arquivo(ARQ, buf, sizeof buf) > 0);
        assert(strcmp(buf, "preservar\n") == 0);
        lse_destruir(l, NULL); /* musicas na pilha: nao liberar */
    }
}

static void limite_de_79_bytes(void)
{
    char buf[1024];
    t_lse *l = lse_criar();
    assert(l != NULL);
    t_musica m = {1, "", "A", 1};
    memset(m.titulo, 'a', 79); /* 79 bytes + '\0' no vetor de 80: valido */
    m.titulo[79] = '\0';
    assert(lse_inserir_fim(l, &m) == 1);
    assert(biblioteca_salvar(l, ARQ) == 1);
    assert(ler_arquivo(ARQ, buf, sizeof buf) == 1 + 1 + 79 + 1 + 1 + 1 + 1 + 1); /* "1;" + 79 + ";A;1\n" */
    lse_destruir(l, NULL);
}

static void argumentos_invalidos(void)
{
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(biblioteca_salvar(NULL, ARQ) == 0);
    assert(biblioteca_salvar(l, NULL) == 0);
    assert(biblioteca_salvar(l, "") == 0);
    assert(biblioteca_salvar(l, "build/pasta_que_nao_existe/arquivo.txt") == 0); /* fopen falha */
    lse_destruir(l, musica_destruir);
}

int main(void)
{
    biblioteca_vazia();
    ordem_formato_e_duplicatas();
    sobrescreve_arquivo_existente();
    registro_invalido_preserva_arquivo();
    limite_de_79_bytes();
    argumentos_invalidos();
    assert(remove(ARQ) == 0);
    puts("test_salvar: OK");
    return 0;
}