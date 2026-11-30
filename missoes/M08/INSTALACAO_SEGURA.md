# Instalação M08
Na raiz do projeto, faça checkpoint Git ou backup. Inspecione o ZIP com `unzip -l MiniPlayer_M08_Incremental.zip` e extraia com `unzip -n MiniPlayer_M08_Incremental.zip -d .`. Não sobrescreva arquivos anteriores.

Execute `make test_m08` se o Makefile principal já inclui `-include $(wildcard missoes/M*/Makefile.incremental)`. Alternativa: `make -f missoes/M08/Makefile.incremental test_m08`. Execute `make test_missoes` para regressão. Os testes dependem das implementações anteriores e da fila. Não altere as asserções para mascarar erros.
