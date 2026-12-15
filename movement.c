#include "movement.h"
#include <stdio.h>

int moves(Board *board, Move *moveArray) {
    int numberOfMoves = 0;

    uint64_t knights = board->sidePlaying == 0 ? board->bitboards[2] : board->bitboards[8];

    uint64_t ownPieces = board->sidePlaying == 0 ? board->occupants[0] : board->occupants[1];

    while (knights) {
        int square = __builtin_ctzll(knights);
        uint64_t moves = ~ownPieces&knightMoveLookup[square];

        while (moves) {
            int numToSquare = __builtin_ctzll(moves);

            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = numToSquare;
            moveArray[numberOfMoves].promotion = none;

            numberOfMoves++;

            moves &= moves -1;
        }

        knights &= knights-1;
    }

    return numberOfMoves;
}