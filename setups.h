#pragma once

#include <stdint.h>

extern uint64_t knightMoveLookup[64];
extern uint64_t kingMoveLookup[64];

typedef enum {
    white,
    black
} color;

typedef struct {
    uint64_t bitboards[12];
    uint64_t occupants[3];
    color sidePlaying;
    uint8_t castleRights;
    uint8_t enPassant;
    uint8_t fiftyMoveCounter;
} Board;

int boardInitializer(Board *board);

int lookupTables();