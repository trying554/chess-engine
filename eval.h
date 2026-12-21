#pragma once

#include "setups.h"
#include "movement.h"

extern int mgPawnTable[64];
extern int egPawnTable[64];

extern int mgKnightTable[64];
extern int egKnightTable[64];

extern int mgBishopTable[64];
extern int egBishopTable[64];

extern int mgRookTable[64];
extern int egRookTable[64];

extern int mgQueenTable[64];
extern int egQueenTable[64];

extern int mgKingTable[64];
extern int egKingTable[64];

int evaluate(Board *board);