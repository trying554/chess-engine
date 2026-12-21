#pragma once

#include "setups.h"
#include "movement.h"

int mgPawnTable[64];
int egPawnTable[64];

int mgKnightTable[64];
int egKnightTable[64];

int mgBishopTable[64];
int egBishopTable[64];

int mgRookTable[64];
int egRookTable[64];

int mgQueenTable[64];
int egQueenTable[64];

int mgKingTable[64];
int egKingTable[64];

int evaluate(Board *board);