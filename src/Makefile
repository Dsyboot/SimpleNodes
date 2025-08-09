# Compiladores y flags
CC = clang
CFLAGS = -ggdb3 -gdwarf-4 -O0 -Qunused-arguments -std=c11 -Wall -Werror -Wextra -Wno-gnu-folding-constant -Wno-sign-compare -Wno-unused-parameter -Wno-unused-variable -Wshadow
LDFLAGS = -lm

# Archivos fuente
C_SOURCES = $(wildcard *.c)
C_TARGETS = $(C_SOURCES:.c=)

TARGETS = $(C_TARGETS) $(CPP_TARGETS)

# Compilar todo
all: $(TARGETS)

# Regla para archivos .c
%: %.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS) nodos.c; \

# Limpieza
clean:
	rm -f $(TARGETS)
