#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "setups.h"

typedef enum {
    queen,
    rook,
    bishop,
    knight,
    none
} Promotion;

typedef struct {
    int from;
    int to;
    Promotion promotion;
} Move;

int moves(Board *board, Move *moveArray);

#endif