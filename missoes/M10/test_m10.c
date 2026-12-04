#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "musica.h"
#include "lse.h"
#include "persistencia.h"
#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif
#define ARQ "build/m10_teste.txt"
static void escrever(const char *s) {
    FILE *f = fopen(ARQ, "wb"); assert(f);
    assert(fputs(s, f) >= 0); assert(fclose(f) == 0);
}
static const t_musica esperado[] = {{1,"Aquarela","Toquinho",240},{2,"Asa Branca","Luiz Gonzaga",180},{1,"Aquarela","Toquinho",240}};
static int i;
static void conferir(void *v) {
    const t_musica *m = v; assert(m && i < 3);
    assert(m->id == esperado[i].id && m->duracao == esperado[i].duracao);
    assert(strcmp(m->titulo, esperado[i].titulo)==0);
    assert(strcmp(m->artista, esperado[i].artista)==0); ++i;
}
int main(void) {
    t_lse *l = lse_criar(); assert(l);
    assert(biblioteca_salvar(l, ARQ)==1);
    t_lse *r = biblioteca_carregar(ARQ); assert(r && lse_tamanho(r)==0);
    lse_destruir(r, musica_destruir);
    for (int j=0;j<3;j++) {
        t_musica *m=musica_criar(esperado[j].id, esperado[j].titulo, esperado[j].artista, esperado[j].duracao);
        assert(m && lse_inserir_fim(l,m)==1);
    }
    assert(biblioteca_salvar(l,ARQ)==1);
    FILE *f=fopen(ARQ,"r"); assert(f);
    char linha[256];
    assert(fgets(linha,sizeof linha,f) && strcmp(linha,"1;Aquarela;Toquinho;240\n")==0);
    assert(fclose(f)==0);
    i=0; lse_percorrer(l,conferir); assert(i==3);
    lse_destruir(l,musica_destruir);
    r=biblioteca_carregar(ARQ); assert(r && lse_tamanho(r)==3);
    i=0; lse_percorrer(r,conferir); assert(i==3); lse_destruir(r,musica_destruir);
    escrever("1;Aquarela;Toquinho;240\r\n2;Asa Branca;Luiz Gonzaga;180\n1;Aquarela;Toquinho;240");
    r=biblioteca_carregar(ARQ); assert(r); i=0; lse_percorrer(r,conferir); assert(i==3); lse_destruir(r,musica_destruir);
    const char *invalidos[]={"1;A;B;-1\n","x;A;B;1\n","1;;B;1\n","1;A;B;1;extra\n","1;A;B\n","1;A;B;999999999999999999999\n","1;A;B;1\n\n","1;A;B;1\n2;C;D;x\n","1;A;B;1x\n"};
    for(size_t j=0;j<sizeof invalidos/sizeof *invalidos;j++){ escrever(invalidos[j]); assert(biblioteca_carregar(ARQ)==NULL); }
    f=fopen(ARQ,"wb"); assert(f); assert(fputs("1;",f)>=0); for(int j=0;j<300;j++) assert(fputc('a',f)!=EOF); assert(fputs(";B;1\n",f)>=0); assert(fclose(f)==0); assert(!biblioteca_carregar(ARQ));
    f=fopen(ARQ,"wb"); assert(f); const char bin[]="1;A\0X;B;1\n"; assert(fwrite(bin,1,sizeof bin-1,f)==sizeof bin-1); assert(fclose(f)==0); assert(!biblioteca_carregar(ARQ));
    l=lse_criar(); assert(l); t_musica *m=musica_criar(3,"A;B","C",1); assert(m && lse_inserir_fim(l,m));
    escrever("preservar\n"); assert(!biblioteca_salvar(l,ARQ)); f=fopen(ARQ,"r"); assert(f); assert(fgets(linha,sizeof linha,f) && strcmp(linha,"preservar\n")==0); assert(fclose(f)==0);
    assert(!biblioteca_salvar(l,NULL)); assert(!biblioteca_salvar(NULL,ARQ)); assert(!biblioteca_carregar(NULL));
    lse_destruir(l,musica_destruir); assert(remove(ARQ)==0); assert(!biblioteca_carregar(ARQ));
    puts("M10: testes passaram"); return 0;
}
