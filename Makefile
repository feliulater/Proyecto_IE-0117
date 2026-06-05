CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LIBS = -lsqlite3

SRC = src/main.c
OUT = build/finanzas

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) $(LIBS)

run: all
	./$(OUT)

clean:
	rm -f $(OUT)
