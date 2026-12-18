#pragma once

#include "setups.h"

typedef enum {
    queen,
    rook,
    bishop,
    knight,
    enPassant,
    castle,
    none
} Flags;

typedef struct {
    int from;
    int to;
    Flags flags;
} Move;

int moves(Board *board, Move *moveArray);