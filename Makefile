CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
BUILD = build
APP = $(BUILD)/miniplayer
.PHONY: all test clean
all: $(APP)
$(BUILD):
	mkdir -p $(BUILD)
APP_SRC = src/main.c src/miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c
$(APP): $(APP_SRC) $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) $(APP_SRC) -o $@
$(BUILD)/test_musica: tests/test_musica.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_lse: tests/test_lse.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_pilha: tests/test_pilha.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_fila: tests/test_fila.c src/fila.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
# Teste proprio da M11: sessao (cadastro, duplicatas, carga invalida) e menu por roteiro
APP_TEST_SRC = tests/test_app_m11.c src/miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c
$(BUILD)/test_app: $(APP_TEST_SRC) $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) $(APP_TEST_SRC) -o $@

.PHONY: test_app test_app_san
test_app: $(BUILD)/test_app
	./$(BUILD)/test_app

test_app_san: | $(BUILD)
	$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer $(APP_TEST_SRC) -o $(BUILD)/test_app_san
	ASAN_OPTIONS=detect_leaks=1 ./$(BUILD)/test_app_san

test: $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila $(BUILD)/test_app
	@set -e; for t in $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila $(BUILD)/test_app; do echo "== $$t =="; ./$$t; done
clean:
	rm -rf $(BUILD)

TESTES_MISSOES :=
-include $(wildcard missoes/M*/Makefile.incremental)
.PHONY: test_missoes
test_missoes: $(TESTES_MISSOES)

# Demonstracao M11: roda os roteiros de docs/roteiro-m11 em ordem (4 execucoes do programa)
.PHONY: roteiro_m11
roteiro_m11: $(APP)
	@rm -f $(BUILD)/roteiro_biblioteca.txt
	@set -e; for r in docs/roteiro-m11/0*.txt; do echo; echo "################ $$r"; ./$(APP) --roteiro < $$r; done