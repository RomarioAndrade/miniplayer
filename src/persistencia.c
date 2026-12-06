#include "persistencia.h" // prototipos de biblioteca_salvar e biblioteca_carregar
#include "musica.h"       // t_musica, musica_criar e musica_destruir
#include <ctype.h>        // isdigit
#include <errno.h>        // errno e ERANGE (estouro detectado por strtol)
#include <limits.h>       // INT_MIN e INT_MAX
#include <stddef.h>       // size_t
#include <stdio.h>        // FILE, fopen, fprintf, fgetc, ferror, fclose
#include <stdlib.h>       // strtol
#include <string.h>       // memchr, strchr, strlen
#include "lse.h"          // t_lse e operacoes da lista (opaca)

/* Contexto privado e temporario do percurso: o callback de lse_percorrer recebe so a
   carga, entao o arquivo e o indicador de erro ficam aqui. Solucao sequencial, nao
   reentrante e nao thread-safe; e reinicializado a cada chamada de biblioteca_salvar. */
static FILE *ctx_arquivo; // arquivo onde o callback gravar escreve
static int ctx_erro;      // vira 1 quando algum callback encontra erro

/* Campo de texto valido: 1 a 79 bytes, com NUL dentro do vetor e sem ';', CR ou LF. */
static int campo_valido(const char *s, size_t capacidade)
{
    //essa linha abaixo é para evitar que o memchr acesse memoria fora do vetor, caso nao tenha NUL
    const char *fim = memchr(s, '\0', capacidade); // procura o '\0' so dentro dos 'capacidade' bytes
    if (fim == NULL)                               // nao achou '\0': string nao terminada
    {
        return 0;                                  // invalido
    }
    size_t n = (size_t)(fim - s);                  // comprimento = distancia ate o '\0'
    if (n < 1 || n > 79)                           // vazio ou maior que 79 bytes
    {
        return 0;                                  // invalido
    }
    for (size_t i = 0; i < n; i++)                 // percorre cada byte do campo
    {
        if (s[i] == ';' || s[i] == '\r' || s[i] == '\n') // separador ou quebra de linha quebrariam o formato
        {
            return 0;                              // invalido
        }
    }
    return 1;                                      // passou em todas as regras: valido
}

/* Musica valida para gravar: nao NULL, duracao nao negativa, titulo e artista validos. */
static int musica_valida(const t_musica *m)
{
    return m != NULL && m->duracao >= 0 &&               // ponteiro existe e duracao >= 0
           campo_valido(m->titulo, sizeof m->titulo) &&  // titulo dentro das regras (vetor de 80)
           campo_valido(m->artista, sizeof m->artista);  // artista dentro das regras (vetor de 80)
}

/* Percurso de validacao: marca erro se algum registro nao puder ser gravado. */
static void validar(void *carga)
{
    if (!musica_valida(carga)) // esta musica nao pode ser gravada?
    {
        ctx_erro = 1;          // registra o erro no contexto (o percurso continua, mas o resultado ja e erro)
    }
}

/* Percurso de gravacao: uma musica por linha. Depois do primeiro erro, nao escreve mais. */
static void gravar(void *carga)
{
    if (ctx_erro)                 // ja houve erro de escrita antes?
    {
        return;                   // nao tenta escrever mais nada
    }
    const t_musica *m = carga;    // converte a carga generica para musica
    if (fprintf(ctx_arquivo, "%d;%s;%s;%d\n", m->id, m->titulo, m->artista, m->duracao) < 0) // escreve "id;titulo;artista;duracao\n"
    {
        ctx_erro = 1;             // fprintf negativo = falha de escrita
    }
}

/* Devolve 1 se todas as escritas e o fclose tiverem sucesso; 0 em erro. Nao altera a lista. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)
{
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') // argumentos invalidos
    {
        return 0;                                                   // erro sem tocar em nada
    }

    /* 1) Valida tudo antes de abrir com "w": assim um registro invalido nao apaga o arquivo. */
    ctx_arquivo = NULL;                 // validacao nao usa arquivo
    ctx_erro = 0;                       // zera o indicador de erro desta chamada
    lse_percorrer(biblioteca, validar); // chama validar para cada musica da lista
    if (ctx_erro)                       // alguma musica invalida?
    {
        return 0;                       // erro: o arquivo antigo continua intacto
    }

    /* 2) Grava; confere cada escrita (em gravar) e o fechamento. */
    FILE *f = fopen(caminho, "w");      // abre para escrita (cria ou apaga o conteudo antigo)
    if (f == NULL)                      // nao conseguiu abrir (pasta inexistente, sem permissao...)
    {
        return 0;                       // erro
    }
    ctx_arquivo = f;                    // entrega o arquivo ao callback gravar
    ctx_erro = 0;                       // zera o erro antes de gravar
    lse_percorrer(biblioteca, gravar);  // grava uma linha por musica, na ordem da lista
    int erro = ctx_erro;                // guarda se alguma escrita falhou
    ctx_arquivo = NULL;                 // limpa o contexto (o FILE* vai ser fechado)
    if (fclose(f) != 0)                 // fecha; fclose descarrega o buffer e tambem pode falhar
    {
        erro = 1;                       // falha ao fechar tambem e erro
    }
    return erro ? 0 : 1;                // 1 se tudo deu certo, 0 caso contrario
}

/* ---------------------------- Etapa B: carregar ---------------------------- */

/* Comporta qualquer registro valido: 11 + 1 + 79 + 1 + 79 + 1 + 11 + CR + NUL < 256. */
#define TAM_LINHA 256 // tamanho do buffer de leitura de uma linha

/* Le uma linha com fgetc, sem o LF (e sem o CR final, se houver CRLF).
   Retorna 1 se leu uma linha (pode ser vazia), 0 no fim do arquivo sem bytes pendentes,
   -1 em erro: linha longa demais, NUL embutido ou erro de leitura (ferror). */
static int ler_linha(FILE *f, char *buf, size_t capacidade)
{
    size_t n = 0;                                   // quantos bytes ja foram guardados em buf
    int c;                                          // byte lido (int para caber o EOF)
    // Leitura da linha.
    while ((c = fgetc(f)) != EOF && c != '\n')      // le byte a byte ate o fim do arquivo ou o LF
    {
        if (c == '\0' || n + 1 >= capacidade)       // NUL embutido, ou nao sobra espaco para o '\0' final
        {
            return -1;                              // erro: NUL no arquivo ou linha longa demais
        }
        buf[n++] = (char)c;                         // guarda o byte e avanca a posicao
    }
    if (ferror(f))                                  // o EOF veio de uma falha de leitura?
    {
        return -1;                                  // erro de E/S
    }
    if (c == EOF && n == 0)                         // chegou ao fim sem ler nenhum byte
    {
        return 0; /* fim do arquivo: nada pendente (inclui arquivo de zero bytes) */
    }
    if (n > 0 && buf[n - 1] == '\r')                // ultimo byte antes do LF e um CR?
    {
        n--; /* aceita CRLF */                      // descarta o CR
    }
    buf[n] = '\0';                                  // termina a string
    return 1;                                       // leu uma linha (vazia ou nao)
}

/* Divide a linha em exatamente 4 campos, trocando cada ';' por '\0'.
   Campos vazios sao preservados (viram strings vazias). Retorna 0 se faltar ou sobrar campo. */
static int separar_campos(char *linha, char *campos[4])
{
    campos[0] = linha;                              // o primeiro campo comeca no inicio da linha
    for (int k = 1; k < 4; k++)                     // procura os 3 separadores que faltam
    {
        char *sep = strchr(campos[k - 1], ';');     // proximo ';' a partir do campo anterior
        if (sep == NULL)                            // nao tem mais ';'
        {
            return 0;                               // faltam campos
        }
        *sep = '\0';                                // termina o campo anterior no lugar do ';'
        campos[k] = sep + 1;                        // o campo seguinte comeca logo depois
    }
    return strchr(campos[3], ';') == NULL;          // 1 se nao sobrou ';' (sem campo extra), 0 se sobrou
}

/* Converte um inteiro decimal: sinal opcional seguido de digitos, sem espacos, consumido
   por inteiro e dentro do intervalo de int. Retorna 1 e grava em *saida; 0 se invalido. */
static int ler_int(const char *s, int *saida)
{
    const char *p = s;                              // ponteiro auxiliar para olhar o comeco do texto
    if (*p == '+' || *p == '-')                     // tem sinal?
    {
        p++;                                        // pula o sinal
    }
    if (!isdigit((unsigned char)*p))                // depois do sinal precisa vir um digito
    {
        return 0; /* vazio, so sinal, espaco inicial ou letra */
    }
    char *fim;                                      // strtol aponta aqui onde parou de ler
    errno = 0;                                      // zera errno para detectar estouro desta chamada
    long v = strtol(s, &fim, 10);                   // converte o texto em base 10
    if (errno == ERANGE || *fim != '\0' || v < INT_MIN || v > INT_MAX) // estourou long, sobrou texto ou nao cabe em int
    {
        return 0;                                   // numero invalido
    }
    *saida = (int)v;                                // devolve o valor ja convertido para int
    return 1;                                       // sucesso
}

/* Cria a musica descrita por uma linha ja lida. Retorna NULL se a linha for invalida. */
static t_musica *musica_da_linha(char *linha)
{
    char *campos[4];                                // ponteiros para id, titulo, artista e duracao
    int id, duracao;                                // valores numericos convertidos
    if (!separar_campos(linha, campos) ||                       // precisa ter exatamente 4 campos
        !ler_int(campos[0], &id) ||                             // id: inteiro valido
        !campo_valido(campos[1], strlen(campos[1]) + 1) ||      // titulo: 1 a 79 bytes, sem ';' CR LF
        !campo_valido(campos[2], strlen(campos[2]) + 1) ||      // artista: mesmas regras
        !ler_int(campos[3], &duracao) || duracao < 0)           // duracao: inteiro valido e nao negativo
    {
        return NULL;                                // alguma regra falhou: linha invalida
    }
    return musica_criar(id, campos[1], campos[2], duracao);     // aloca a musica com os campos validados
}

/* Retorna nova lista proprietaria das musicas, na ordem do arquivo; NULL em qualquer erro.
   Em erro, fecha o arquivo e destroi a lista parcial. Nao toca em nenhuma outra biblioteca. */
t_lse *biblioteca_carregar(const char *caminho)
{
    if (caminho == NULL || caminho[0] == '\0')      // caminho invalido
    {
        return NULL;                                // erro
    }
    FILE *f = fopen(caminho, "r");                  // abre o arquivo para leitura
    if (f == NULL)                                  // nao existe ou sem permissao
    {
        return NULL;                                // erro
    }
    t_lse *biblioteca = lse_criar();                // cria a lista nova que vai receber as musicas
    if (biblioteca == NULL)                         // faltou memoria para a lista
    {
        fclose(f);                                  // nao deixa o arquivo aberto
        return NULL;                                // erro
    }

    char linha[TAM_LINHA];                          // buffer de uma linha
    int erro = 0;                                   // vira 1 se algo der errado
    int r;                                          // resultado de ler_linha (1, 0 ou -1)
    while ((r = ler_linha(f, linha, sizeof linha)) != 0) // repete ate o fim do arquivo
    {
        t_musica *m = (r < 0) ? NULL : musica_da_linha(linha); // erro de leitura vira NULL; senao monta a musica
        if (m == NULL)                              // leitura falhou, linha invalida ou sem memoria
        {
            erro = 1;                               // marca o erro
            break;                                  // para de ler
        }
        if (!lse_inserir_fim(biblioteca, m))        // insere no fim para manter a ordem do arquivo
        {
            musica_destruir(m); /* ainda nao pertence a lista */
            erro = 1;                               // marca o erro
            break;                                  // para de ler
        }
    }

    if (fclose(f) != 0)                             // fecha o arquivo e confere o retorno
    {
        erro = 1;                                   // falha ao fechar tambem e erro
    }
    if (erro)                                       // houve qualquer erro?
    {
        lse_destruir(biblioteca, musica_destruir);  // libera a lista parcial e todas as musicas dela
        return NULL;                                // erro
    }
    return biblioteca;                              // sucesso: o chamador agora e dono da lista
}
