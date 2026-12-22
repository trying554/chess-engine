#pragma once

#include "eval.h"

extern size_t transpositionEntries;

typedef enum {
    EMPTY,
    EXACT,
    LOWERBOUND,
    UPPERBOUND
} entryType;

typedef struct {
    uint64_t hash;
    Move bestMove;
    uint8_t depth;
    int32_t score;
    uint8_t type;
} Entry;

extern Entry *transpositionTable;

int search(Board *board, int depth,int ply, Move *outBestMove, int alpha, int beta);

int betterSearch(Board *board, int maxDepth, Move *outBestMove);