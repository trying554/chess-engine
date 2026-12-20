CC = gcc
CFLAGS = -O3 -mbmi2 -Wall -Wextra -g

ALLSRCS = $(wildcard *.c)
COMMONSRCS = $(filter-out engine.c perft.c, $(ALLSRCS))
COMMONOBJS = $(COMMONSRCS:.c=.o)

all: engine perft

engine: engine.o $(COMMONOBJS)
	$(CC) $(CFLAGS) -o $@ $^

perft: perft.o $(COMMONOBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o engine perft
