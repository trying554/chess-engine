CC = gcc
CFLAGS = -O3 -mbmi2 -Wall -Wextra -g

ALLSRCS = $(wildcard *.c)
COMMONSRCS = $(filter-out engine.c perft.c, $(ALLSRCS))

all: engine perft

engine: engine.c $(COMMONSRCS)
	$(CC) $(CFLAGS) -o $@ $^

perft: perft.c $(COMMONSRCS)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f engine perft