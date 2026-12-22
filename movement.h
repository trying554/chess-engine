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

uint64_t hash(Board *board);

int reorderedMoves(Board *board, Move *moveArray, int ply, Move transpositionTableMove);

int makeMove(Board *board, Move move);

bool isMoveLegal(Board *board, Move move);

bool isKingInCheck(Board *board);