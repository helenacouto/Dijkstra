CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

dijkstra: main.o Grafo.o
	$(CC) $(CFLAGS) -o dijkstra main.o Grafo.o

main.o: main.c Grafo.h
	$(CC) $(CFLAGS) -c main.c

Grafo.o: Grafo.c Grafo.h
	$(CC) $(CFLAGS) -c Grafo.c

clean:
	rm -f *.o dijkstra
