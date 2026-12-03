# Instalação M09
Na raiz do projeto, faça checkpoint Git e execute:
```sh
unzip -n MiniPlayer_M09_Incremental.zip -d .
make test_m09
make test_missoes
```
Se não configurou a inclusão automática, acrescente ao final do Makefile principal (uma única vez):
```makefile
-include $(wildcard missoes/M*/Makefile.incremental)
```
Alternativa: `make -f missoes/M09/Makefile.incremental test_m09`. Não substitua arquivos anteriores. Os testes só compilam após declarar as novas operações. Consulte o README anterior para o alvo agregado.
