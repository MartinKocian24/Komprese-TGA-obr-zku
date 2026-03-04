# Projekt: Komprese TGA obrázku
# Autor: Martin Kocián, KOC0373
# Datum: 30.12. 2025

CC=gcc
CFLAGS= -std=c99 -pedantic -Wall -Wextra -g
NAME = jbk

$(NAME): main.o compress.o decompress.o
	$(CC) $(CFLAGS) main.o compress.o decompress.o -o $(NAME)

main.o: main.c compress.h decompress.h spolecne.h
	$(CC) $(CFLAGS) -c main.c -o main.o

compress.o: compress.c compress.h spolecne.h
	$(CC) $(CFLAGS) -c compress.c -o compress.o

decompress.o: decompress.c decompress.h spolecne.h
	$(CC) $(CFLAGS) -c decompress.c -o decompress.o

clean-exe:
	rm -f $(NAME)

clean-obj:
	rm -f *.o

clean: clean-exe clean-obj