#include <stdio.h>

#include "search.h"

int plies = 6;

int main(void) {
    Board board = {0};
    Move bestMove = {0};

    lookupTables();
    boardInitializer(&board);

    search(&board,plies,&bestMove);
    printf("Move square %d to square %d\n",bestMove.from,bestMove.to);

    printf("\nPress Enter to exit.");
    getchar();

    return 0;
}