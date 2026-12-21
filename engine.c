#include "useradditions.h"

int plies = 8;

int main(void) {
    Board board = {0};

    lookupTables();
    boardInitializer(&board);

    char charSide[16];

    printf("Enter your side (White/Black): ");
    if (fgets(charSide, sizeof(charSide), stdin) == NULL) return -1;

    int side = tolower(charSide[0]) == 'w' ? 0 : 1;

    while (true) {
        move(&board,side);
    }

    printf("\nPress Enter to exit.");
    getchar();

    return 0;
}