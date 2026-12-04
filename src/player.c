#include "player.h"
#include "pilha.h"
#include "fila.h"
#include <stddef.h>
#include <stdlib.h>

/* M07: representação privada do controlador de navegação. */
struct player
{
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
    t_fila *reproducao;
};

t_player *player_criar(void)
{
    t_player *p = malloc(sizeof(t_player));
    if (p == NULL){
        return NULL;
    }
    p->historico = pilha_criar();
    if (p->historico == NULL){
        free(p);
        return NULL;
    }
    p->avanco = pilha_criar();
    if (p->avanco == NULL){
        pilha_destruir(p->historico,NULL);
        free(p);
        return NULL;
    }
    p->reproducao = fila_criar();
    if (p->reproducao == NULL)
    {
        pilha_destruir(p->historico,NULL);
        pilha_destruir(p->avanco,NULL);
        free(p);
        return NULL;
    }
    
    p->atual = NULL;
    return p;
}

int player_reproduzir(t_player *p, t_musica *m)
{
    if (p == NULL || m == NULL) {
        return 0;
    }

    /* Mesma referência: sucesso sem alteração (preserva o avanço). */
    if (m == p->atual) {
        return 1;
    }

    /* Primeira reprodução não empilha NULL. Se empilhar falhar, nada muda. */
    if (p->atual != NULL) {
        if (pilha_empilhar(p->historico, p->atual) == 0) {
            return 0;
        }
    }

    p->atual = m;

    /* Esvazia o avanço sem liberar as músicas: O(k). */
    while (pilha_desempilhar(p->avanco) != NULL) {
    }

    return 1;
}

int player_anterior(t_player *p)
{
    if (p == NULL)
    {
        return 0;
    }

    /* Consulta o topo antes de remover: se o histórico estiver vazio, nada muda. */
    t_musica *anterior = pilha_topo(p->historico);
    if (anterior == NULL)
    {
        return 0;
    }

    /* Única operação que pode falhar: se falhar, o estado continua intacto. */
    if (pilha_empilhar(p->avanco, p->atual) == 0)
    {
        return 0;
    }

    /* Só efetiva a transferência depois da inserção bem-sucedida. */
    pilha_desempilhar(p->historico);
    p->atual = anterior;
    return 1;
}

int player_avancar(t_player *p)
{
    if (p == NULL) {
        return 0;
    }

    /* Consulta o topo antes de remover: se o avanço estiver vazio, nada muda. */
    t_musica *proxima = pilha_topo(p->avanco);
    if (proxima == NULL) {
        return 0;
    }

    /* Única operação que pode falhar: se falhar, o estado continua intacto. */
    if (pilha_empilhar(p->historico, p->atual) == 0) {
        return 0;
    }

    /* Só efetiva a transferência depois da inserção bem-sucedida. */
    pilha_desempilhar(p->avanco);
    p->atual = proxima;
    return 1;
}

t_musica *player_atual(const t_player *p)
{
    if (p == NULL) {
        return NULL;
    }
    return p->atual;
}

void player_destruir(t_player *p)
{
    if (p == NULL) {
        return;
    }
    /* NULL como destruidor: as músicas pertencem ao chamador. */
    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    fila_destruir(p->reproducao, NULL);
    free(p);
}

int player_enfileirar(t_player *p, t_musica *m)
{
    if (p == NULL || m == NULL) {
        return 0;
    }
    return fila_enfileirar(p->reproducao, m);
}

t_musica *player_proxima(const t_player *p)
{
    if (p == NULL) {
        return NULL;
    }
    /* Só consulta a frente: a fila não muda. */
    return fila_frente(p->reproducao);
}

int player_proximo(t_player *p)
{
    if (p == NULL) {
        return 0;
    }

    /* Consulta a frente antes de retirar: se a fila estiver vazia, nada muda. */
    t_musica *proxima = fila_frente(p->reproducao);
    if (proxima == NULL) {
        return 0;
    }

    /* Única etapa que pode falhar (empilhar a atual no histórico): se falhar,
       a música continua na frente da fila e o estado anterior fica intacto. */
    if (player_reproduzir(p, proxima) == 0) {
        return 0;
    }

    /* Só retira da fila depois que a reprodução deu certo (não aloca, não falha). */
    fila_desenfileirar(p->reproducao);
    return 1;
}

