.RECIPEPREFIX = >
CC = gcc
CFLAGS = -ggdb -Werror -pg -Wextra -std=gnu11 -Wno-unused-result -mglibc -Wuninitialized -march=x86-64 -Wpedantic -Wall
ALVO = isadora_martins_circuito_caminho

all: $(ALVO)

$(ALVO): $(ALVO).c
> $(CC) $(CFLAGS) -o $(ALVO) $(ALVO).c

clean:
> rm -f $(ALVO) gmon.out
> rm -f isadora_martins_t1_b1_circuito_caminho.saida

.PHONY: all clean
