# Kompilátor a flagy
CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -pedantic -g -O2

# Název výsledného programu
TARGET  = keyfilter

# Seznam zdrojových souborů
SRC     = keyfilter.c

# Odvození seznamu objektových souborů (.o) ze zdrojových (.c)
OBJ     = $(SRC:.c=.o)

# Výchozí cíl - když napíšeš jen "make"
all: $(TARGET)

# Jak vyrobit spustitelný soubor z .o souborů
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

# Obecné pravidlo pro překlad .c -> .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Pomocný cíl pro spuštění programu
run: $(TARGET)
	./$(TARGET)

# Úklid - smazání binárek a objektů
clean:
	rm -f $(OBJ) $(TARGET)

# Tyto cíle nejsou skutečné soubory
.PHONY: all run clean
