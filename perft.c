#include <stdio.h>
#include <inttypes.h>
#include "search.h"

int plies = 3;
size_t transpositionEntries = 1ULL << 23;

uint64_t perft(Board *board, int depth) {
    if (depth == 0) return 1;
    Move moveArray[256];

    int numberOfMoves = moves(board,moveArray);

    uint64_t num = 0;

    for (int i = 0; i<numberOfMoves; i++) {
        Board boardCopy = *board;

        if (isMoveLegal(&boardCopy,moveArray[i]) == false) {
            continue;
        }

        makeMove(&boardCopy,moveArray[i]);

        num += perft(&boardCopy, depth - 1);
    }

    return num;
}

int main() {
    Board board = {0};

    hashValueInit();
    lookupTables();
    boardInitializer(&board);

    transpositionTable = calloc(transpositionEntries,sizeof(Entry));

    printf("%" PRIu64 "\n", perft(&board,plies));

    printf("\nPress Enter to exit.");
    getchar();

    return 0;
}