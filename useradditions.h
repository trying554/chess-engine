#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "search.h"

typedef struct {
    char *name;
    Flags value;
} FlagMap;

FlagMap flagtable[];

void squareIndexToSquare(int square, char out[3]);
int squareToSquareIndex(char square[3]);
void printMove(Move move);
int inputMove(Move *moveArray,Move *moveOut, char *moveIn, int numMoves);
void move(Board *board, int side);