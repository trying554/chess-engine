#include <stdio.h>

#include "movement.h"

int main(void) {
    Board board = {0};
    Move moveArray[256];

    lookupTables();
    boardInitializer(&board);

    int numberOfMoves = moves(&board,moveArray);

    for (int i = 0; i < numberOfMoves; i++) {
        printf("Move %d: from %d to %d\n", i, moveArray[i].from, moveArray[i].to); //This loop is just for testing.
    }

    printf("\nPress Enter to exit.");
    getchar();

    return 0;
}