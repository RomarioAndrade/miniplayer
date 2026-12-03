CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
BUILD = build
APP = $(BUILD)/miniplayer
.PHONY: all test clean
all: $(APP)
$(BUILD):
	mkdir -p $(BUILD)
$(APP): src/main.c src/miniplayer.c include/miniplayer.h | $(BUILD)
	$(CC) $(CFLAGS) src/main.c src/miniplayer.c -o $@
$(BUILD)/test_musica: tests/test_musica.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_pilha: tests/test_pilha.c src/pilha.c src/lse.c include/pilha.h include/lse.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_pilha.c src/pilha.c src/lse.c -o $@
test: $(BUILD)/test_musica $(BUILD)/test_pilha
	@set -e; for t in $(BUILD)/test_musica $(BUILD)/test_pilha; do echo "== $$t =="; ./$$t; done
clean:
	rm -rf $(BUILD)

# -----------------------------------------------------------
# MiniPlayer: testes incrementais das missões
# -----------------------------------------------------------

# Descobre automaticamente as missões instaladas.
ARQUIVOS_MISSOES := $(wildcard missoes/M*/Makefile.incremental)

# Define os nomes dos testes, inclusive o da M02.
TESTES_MISSOES := $(patsubst missoes/M%/Makefile.incremental,test_m%,$(ARQUIVOS_MISSOES))

# Incorpora as regras de cada missão, sem alterar seus arquivos.
-include $(ARQUIVOS_MISSOES)

.PHONY: test_missoes

# Executa todos os testes das missões instaladas.
test_missoes: $(TESTES_MISSOES)

# M09: o player passou a usar a fila, então o teste da M07 (que compila src/player.c)
# também precisa de src/fila.c. A receita do kit usa $(filter %.c,$^), e $^ reúne os
# pré-requisitos de todas as regras do alvo, então basta acrescentá-los aqui.
build/test_m07_incremental: src/fila.c include/fila.h
