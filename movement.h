#pragma once

#include "setups.h"

typedef enum {
    rook,
    knight,
    bishop,
    queen,
    enPassant,
    castleK,
    castleQ,
    none
} Flags;

typedef struct {
    int from;
    int to;
    Flags flags;
} Move;

int moves(Board *board, Move *moveArray);

int reorderedMoves(Board *board, Move *moveArray, int ply);

int makeMove(Board *board, Move move);

bool isMoveLegal(Board *board, Move move);

bool isKingInCheck(Board *board);