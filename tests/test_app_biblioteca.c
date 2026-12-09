/* Teste proprio da M11 (parte do Joao): comandos da biblioteca e tratamento de entradas invalidas
 * da aplicacao de terminal. Usa so miniplayer_comando, sem o menu interativo.
 * Compile com src/miniplayer.c e os modulos (sem src/main.c); use o diretorio build/. */
#define _POSIX_C_SOURCE 200809L /* dup, dup2 e fileno, para capturar a saida do comando */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "miniplayer.h"

#define ARQ_SAIDA "build/app_saida.txt"
#define ARQ_BIB "build/app_biblioteca.txt"
#define ARQ_DADOS "build/app_dados.txt"

/* Le o arquivo inteiro em buf (terminado em '\0'); devolve o numero de bytes, ou -1 se nao abrir. */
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

static void escrever(const char *caminho, const char *texto)
{
    FILE *f = fopen(caminho, "wb");
    assert(f != NULL);
    assert(fputs(texto, f) >= 0);
    assert(fclose(f) == 0);
}

/* Executa um comando guardando em buf tudo o que ele escreve na saida padrao. */
static int executar(t_miniplayer *app, const char *linha, char *buf, size_t cap)
{
    fflush(stdout);
    int salvo = dup(1);
    FILE *f = fopen(ARQ_SAIDA, "w");
    assert(salvo >= 0 && f != NULL);
    assert(dup2(fileno(f), 1) >= 0);
    int r = miniplayer_comando(app, linha);
    fflush(stdout);
    assert(dup2(salvo, 1) >= 0);
    close(salvo);
    fclose(f);
    assert(ler_arquivo(ARQ_SAIDA, buf, cap) >= 0);
    return r;
}

/* Conteudo da biblioteca: o proprio comando salvar grava no formato M10 e o teste le o arquivo. */
static void conteudo(t_miniplayer *app, char *buf, size_t cap)
{
    char saida[512];
    assert(executar(app, "salvar " ARQ_BIB, saida, sizeof saida) == MP_OK);
    assert(ler_arquivo(ARQ_BIB, buf, cap) >= 0);
}

static t_miniplayer *novo(void)
{
    t_miniplayer *app = miniplayer_criar();
    assert(app != NULL);
    return app;
}

/* T57 */
static void cadastrar_e_listar(void)
{
    char saida[1024];
    char bib[512];
    t_miniplayer *app = novo();
    assert(executar(app, "listar", saida, sizeof saida) == MP_OK);
    assert(strstr(saida, "Biblioteca vazia") != NULL);
    assert(executar(app, "cadastrar 1;Aquarela;Toquinho;240", saida, sizeof saida) == MP_OK);
    assert(strstr(saida, "Cadastrada") != NULL);
    assert(executar(app, "cadastrar 2 ; Asa Branca ; Luiz Gonzaga ; 180", saida, sizeof saida) == MP_OK);
    conteudo(app, bib, sizeof bib); /* espacos ao redor dos campos sao removidos; ordem preservada */
    assert(strcmp(bib, "1;Aquarela;Toquinho;240\n2;Asa Branca;Luiz Gonzaga;180\n") == 0);
    assert(executar(app, "listar", saida, sizeof saida) == MP_OK);
    assert(strstr(saida, "1. [id 1] Aquarela") != NULL);
    assert(strstr(saida, "2. [id 2] Asa Branca") != NULL);
    miniplayer_destruir(app);
}

/* T58: limite dos 79 bytes (aceita) e 80 bytes (rejeita, sem cortar o texto) */
static void limite_de_79_bytes(void)
{
    char saida[1024];
    char bib[1024];
    char linha[256];
    char t79[80];
    char t80[81];
    memset(t79, 't', 79);
    t79[79] = '\0';
    memset(t80, 't', 80);
    t80[80] = '\0';
    t_miniplayer *app = novo();
    snprintf(linha, sizeof linha, "cadastrar 1;%s;Art;1", t79);
    assert(executar(app, linha, saida, sizeof saida) == MP_OK);
    snprintf(linha, sizeof linha, "cadastrar 2;%s;Art;1", t80);
    assert(executar(app, linha, saida, sizeof saida) == MP_ERRO);
    assert(strstr(saida, "muito longo") != NULL);
    snprintf(linha, sizeof linha, "cadastrar 3;Titulo;%s;1", t80); /* o mesmo vale para o artista */
    assert(executar(app, linha, saida, sizeof saida) == MP_ERRO);
    conteudo(app, bib, sizeof bib);
    char esperado[256];
    snprintf(esperado, sizeof esperado, "1;%s;Art;1\n", t79); /* so a de 79 bytes entrou */
    assert(strcmp(bib, esperado) == 0);
    miniplayer_destruir(app);
}

/* T59: entradas invalidas nao cadastram nada nem encerram o programa */
static void cadastrar_invalido(void)
{
    static const char *const ruins[] = {
        "cadastrar",
        "cadastrar 1;A;B",
        "cadastrar 1;A;B;1;2",
        "cadastrar x;A;B;1",
        "cadastrar 99999999999;A;B;1",
        "cadastrar 1;;B;1",
        "cadastrar 1;A;   ;1",
        "cadastrar 1;A;B;-5",
        "cadastrar 1;A;B;1.5",
        "cadastrar 1;A;B;"};
    char saida[1024];
    char bib[256];
    t_miniplayer *app = novo();
    assert(executar(app, "cadastrar 7;Ok;Ok;1", saida, sizeof saida) == MP_OK);
    for (size_t i = 0; i < sizeof ruins / sizeof *ruins; i++)
    {
        assert(executar(app, ruins[i], saida, sizeof saida) == MP_ERRO);
        assert(saida[0] != '\0'); /* sempre explica o que houve */
    }
    conteudo(app, bib, sizeof bib);
    assert(strcmp(bib, "7;Ok;Ok;1\n") == 0);
    miniplayer_destruir(app);
}

/* T60: o cadastrar recusa um id que ja existe */
static void cadastrar_id_repetido(void)
{
    char saida[1024];
    char bib[256];
    t_miniplayer *app = novo();
    assert(executar(app, "cadastrar 1;Aquarela;Toquinho;240", saida, sizeof saida) == MP_OK);
    assert(executar(app, "cadastrar 1;Outra;Outro;10", saida, sizeof saida) == MP_ERRO);
    assert(strstr(saida, "já existe") != NULL);
    conteudo(app, bib, sizeof bib);
    assert(strcmp(bib, "1;Aquarela;Toquinho;240\n") == 0);
    miniplayer_destruir(app);
}

/* T61: ids repetidos (so entram por arquivo): localizar mostra todos, com a posicao, e avisa;
   os comandos por id usam a primeira ocorrencia */
static void localizar_ids_duplicados(void)
{
    char saida[1024];
    t_miniplayer *app = novo();
    escrever(ARQ_DADOS, "1;Primeira;X;10\n2;Outra;Y;20\n1;Segunda;Z;30\n");
    assert(executar(app, "carregar " ARQ_DADOS, saida, sizeof saida) == MP_OK);
    assert(executar(app, "localizar 1", saida, sizeof saida) == MP_OK);
    assert(strstr(saida, "1. [id 1] Primeira") != NULL);
    assert(strstr(saida, "3. [id 1] Segunda") != NULL);
    assert(strstr(saida, "aparece 2 vezes") != NULL);
    assert(strstr(saida, "primeira (posição 1)") != NULL);
    assert(executar(app, "localizar 2", saida, sizeof saida) == MP_OK);
    assert(strstr(saida, "aparece") == NULL); /* id unico: sem aviso */
    assert(executar(app, "selecionar 1", saida, sizeof saida) == MP_OK);
    assert(strstr(saida, "Primeira") != NULL && strstr(saida, "Segunda") == NULL);
    miniplayer_destruir(app);
}

/* T62: localizar com id inexistente ou invalido */
static void localizar_invalido(void)
{
    char saida[1024];
    t_miniplayer *app = novo();
    assert(executar(app, "localizar 42", saida, sizeof saida) == MP_ERRO);
    assert(strstr(saida, "Nenhuma música com id 42") != NULL);
    assert(executar(app, "localizar", saida, sizeof saida) == MP_ERRO);
    assert(executar(app, "localizar abc", saida, sizeof saida) == MP_ERRO);
    assert(executar(app, "localizar 5 6", saida, sizeof saida) == MP_ERRO);
    miniplayer_destruir(app);
}

/* T63: a aplicacao nao oferece exclusao, entao nenhuma musica referenciada pode ser removida */
static void exclusao_nao_oferecida(void)
{
    static const char *const nomes[] = {"remover 1", "excluir 1", "apagar 1", "deletar 1"};
    char saida[1024];
    char bib[256];
    t_miniplayer *app = novo();
    assert(executar(app, "cadastrar 1;Aquarela;Toquinho;240", saida, sizeof saida) == MP_OK);
    assert(executar(app, "selecionar 1", saida, sizeof saida) == MP_OK);
    assert(executar(app, "enfileirar 1", saida, sizeof saida) == MP_OK);
    for (size_t i = 0; i < sizeof nomes / sizeof *nomes; i++)
    {
        assert(executar(app, nomes[i], saida, sizeof saida) == MP_ERRO);
        assert(strstr(saida, "desconhecido") != NULL);
    }
    conteudo(app, bib, sizeof bib);
    assert(strcmp(bib, "1;Aquarela;Toquinho;240\n") == 0);
    assert(executar(app, "atual", saida, sizeof saida) == MP_OK); /* a referencia continua valida */
    assert(strstr(saida, "Aquarela") != NULL);
    miniplayer_destruir(app);
}

/* T64: estruturas vazias nao quebram nada */
static void estruturas_vazias(void)
{
    static const char *const comandos[] = {"atual", "proxima", "proximo", "anterior", "avancar"};
    char saida[1024];
    t_miniplayer *app = novo();
    for (size_t i = 0; i < sizeof comandos / sizeof *comandos; i++)
    {
        assert(executar(app, comandos[i], saida, sizeof saida) == MP_ERRO);
        assert(saida[0] != '\0');
    }
    assert(executar(app, "selecionar 1", saida, sizeof saida) == MP_ERRO);
    assert(executar(app, "enfileirar 1", saida, sizeof saida) == MP_ERRO);
    assert(executar(app, "salvar " ARQ_BIB, saida, sizeof saida) == MP_OK); /* salvar vazio e valido */
    miniplayer_destruir(app);
}

/* T65: arquivo invalido ou inexistente no carregar preserva a sessao inteira */
static void carregar_invalido_preserva_sessao(void)
{
    char saida[1024];
    char bib[256];
    t_miniplayer *app = novo();
    assert(executar(app, "cadastrar 1;A;X;1", saida, sizeof saida) == MP_OK);
    assert(executar(app, "cadastrar 2;B;Y;2", saida, sizeof saida) == MP_OK);
    assert(executar(app, "selecionar 1", saida, sizeof saida) == MP_OK);
    assert(executar(app, "enfileirar 2", saida, sizeof saida) == MP_OK);
    escrever(ARQ_DADOS, "9;Bom;Art;10\nlinha invalida\n");
    assert(executar(app, "carregar " ARQ_DADOS, saida, sizeof saida) == MP_ERRO);
    assert(strstr(saida, "não mudou") != NULL);
    assert(executar(app, "carregar build/nao_existe.txt", saida, sizeof saida) == MP_ERRO);
    conteudo(app, bib, sizeof bib);
    assert(strcmp(bib, "1;A;X;1\n2;B;Y;2\n") == 0);
    assert(executar(app, "atual", saida, sizeof saida) == MP_OK);
    assert(strstr(saida, "[id 1]") != NULL);
    assert(executar(app, "proxima", saida, sizeof saida) == MP_OK);
    assert(strstr(saida, "[id 2]") != NULL);
    miniplayer_destruir(app);
}

/* T66: linha vazia, comando desconhecido, sair e argumentos sobrando */
static void interpretador(void)
{
    char saida[1024];
    t_miniplayer *app = novo();
    assert(executar(app, "", saida, sizeof saida) == MP_OK);
    assert(executar(app, "   ", saida, sizeof saida) == MP_OK);
    assert(executar(app, "LISTAR", saida, sizeof saida) == MP_ERRO); /* maiusculas sao outro nome */
    assert(strstr(saida, "desconhecido") != NULL);
    assert(executar(app, "listar extra", saida, sizeof saida) == MP_ERRO);
    assert(executar(app, "ajuda", saida, sizeof saida) == MP_OK);
    assert(strstr(saida, "cadastrar") != NULL && strstr(saida, "carregar") != NULL);
    assert(executar(app, "ajuda x", saida, sizeof saida) == MP_ERRO);
    assert(executar(app, "sair agora", saida, sizeof saida) == MP_ERRO); /* nao encerra */
    assert(executar(app, "sair", saida, sizeof saida) == MP_SAIR);
    assert(miniplayer_comando(NULL, "listar") == MP_ERRO);
    assert(miniplayer_comando(app, NULL) == MP_ERRO);
    miniplayer_destruir(app);
    miniplayer_destruir(NULL); /* destruir NULL e permitido */
}

int main(void)
{
    cadastrar_e_listar();
    limite_de_79_bytes();
    cadastrar_invalido();
    cadastrar_id_repetido();
    localizar_ids_duplicados();
    localizar_invalido();
    exclusao_nao_oferecida();
    estruturas_vazias();
    carregar_invalido_preserva_sessao();
    interpretador();
    puts("M11 (Joao): testes dos comandos da biblioteca e das entradas invalidas passaram.");
    return 0;
}