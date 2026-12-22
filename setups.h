#pragma once

#include <stdint.h>
#include <immintrin.h>

extern uint64_t knightMoveLookup[64];
extern uint64_t kingMoveLookup[64];

extern uint64_t rookLookup[102400];
extern uint64_t rookLookupLocater[64];
extern uint64_t rookLookupMasks[64];

extern uint64_t bishopLookup[5248];
extern uint64_t bishopLookupLocater[64];
extern uint64_t bishopLookupMasks[64];

extern uint64_t hashNumbers[794];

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
    uint64_t hash;
} Board; //fiftyMoveCounter isnt used yet, nor is there 3 fold repetion yet.

void hashValueInit();

int boardInitializer(Board *board);

int lookupTables();