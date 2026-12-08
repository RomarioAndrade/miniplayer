#include <stdio.h>
#include "miniplayer.h"

int main(void)
{
    miniplayer_exibir_apresentacao();
    t_miniplayer *app = miniplayer_criar();
    if (app == NULL)
    {
        fputs("erro: memória insuficiente para iniciar o MiniPlayer.\n", stderr);
        return 1;
    }
    miniplayer_executar(app);
    miniplayer_destruir(app);
    return 0;
}