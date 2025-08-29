# Makefile — Trab3 (Mini-máquina de busca)

CC=gcc
CFLAGS=-Wall -Wextra -O2 -g
LDFLAGS=-lm

SRCS=main.c entrada.c indexador.c stopwords.c pagerank.c
OBJS=$(SRCS:.c=.o)
BIN=trab3

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run:
	@echo "Uso: make run DIR=./dataset"
	@./$(BIN) $(DIR)

val:
	@echo "Valgrind…"
	valgrind --leak-check=full ./$(BIN) $(DIR)

clean:
	rm -f $(OBJS) $(BIN)

.PHONY: all run val clean
