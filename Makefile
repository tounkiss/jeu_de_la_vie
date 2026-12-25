CC = gcc
CFLAGS = -Wall -Wextra

jeu_vie: main.o territoire.o evolution.o
	$(CC) $(CFLAGS) -o jeu_vie main.o territoire.o evolution.o

main.o: main.c jeu_vie.h
	$(CC) $(CFLAGS) -c main.c

territoire.o: territoire.c jeu_vie.h
	$(CC) $(CFLAGS) -c territoire.c

evolution.o: evolution.c jeu_vie.h
	$(CC) $(CFLAGS) -c evolution.c

clean:
	rm -f *.o jeu_vie

.PHONY: clean
