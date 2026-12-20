#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "search.h"

int plies = 8;

typedef struct {
    char *name;
    Flags value;
} FlagMap;

FlagMap flagtable[] = {
    {"rook", rook},
    {"knight", knight},
    {"bishop", bishop},
    {"queen", queen},
    {"enpassant", enPassant},
    {"castlek", castleK},
    {"castleq", castleQ},
    {"none", none}
};

void squareIndexToSquare(int square, char out[3]) {
    out[0] = 'a' + (square & 7);
    out[1] = '1' + (square >> 3);
    out[2] = '\0';  
}

int squareToSquareIndex(char square[3]) {
    int file = square[0] - 'a';
    int rank = square[1] - '1';
    return (rank << 3) | file;
}

void printMove(Move move) {
    const char* promo = "";

    switch (move.flags) {
        case 0:
            promo = "rook";
            break;
        case 1:
            promo = "knight";
            break;
        case 2:
            promo = "bishop";
            break;
        case 3:
            promo = "queen";
            break;
        default:
            break;
    }

    char from[3];
    char to[3];

    squareIndexToSquare(move.from,from);
    squareIndexToSquare(move.to,to);

    if (promo[0] != '\0') {
        printf("Move piece on %s to %s with a promotion to %s\n",from,to,promo);
    } else {
        printf("Move piece on %s to %s\n",from,to);
    }
}

int inputMove(Move *moveArray,Move *moveOut, char *moveIn, int numMoves) {
    char from[3];
    strncpy(from,moveIn,2);
    from[2] = '\0';

    char to[3];
    strncpy(to,moveIn+2,2);
    to[2] = '\0';

    char flags[16] = {0}; 

    for (int i = 0; moveIn[4 + i] != '\0' && i < 15; i++) {
        flags[i] = tolower((unsigned char)moveIn[4 + i]);
    }

    int flag = none;

    for (int i = 0; i<8;i++) {
        if (strcmp(flags,flagtable[i].name) == 0) {
            flag = flagtable[i].value;
            break;
        }
    }
    
    Move move = {squareToSquareIndex(from),squareToSquareIndex(to),flag};

    for (int i = 0; i < numMoves; i++) {
        if (move.from == moveArray[i].from && move.to == moveArray[i].to && move.flags == moveArray[i].flags) {
            *moveOut = moveArray[i];
            return 0;
        }
    }

    for (int i = 0; i < numMoves; i++) {
        if (move.from == moveArray[i].from && move.to == moveArray[i].to) {
            *moveOut = moveArray[i];
            return 0;
        }
    }

    return -1;
}

void move(Board *board, int side) {
    if (side == 0) {
        Move moveArray[256] = {0};
        int moveCount = moves(board,moveArray);

        for (int i = 0; i < moveCount; i++) {
            if (isMoveLegal(board,moveArray[i]) == false) {
                for (int j = i; j < moveCount - 1; j++) {
                    moveArray[j] = moveArray[j + 1];
                }
                moveCount--;
                continue;
            }
        }

         printf("Format your move like square1square2promotion, which square1 moves to square2 and promotion is a pawn promoting if it can, if it cant dont put anything here.\n");

        char moveIn[14];

        if (fgets(moveIn, sizeof(moveIn), stdin) == NULL) return;
        moveIn[strcspn(moveIn, "\n")] = '\0';

        Move move;

        int error = inputMove(moveArray,&move,moveIn,moveCount);

        while (error == -1) {
            printf("This move wasnt found, make sure you formatted it correctly, put the correct flag, and it is legal. ");

            if (fgets(moveIn, sizeof(moveIn), stdin) == NULL) return;
            moveIn[strcspn(moveIn, "\n")] = '\0';

            error = inputMove(moveArray,&move,moveIn,moveCount);
        }

        makeMove(board,move);

        Move bestMove = {0};

        search(board,plies,&bestMove,-999999,999999);
        printf("Engine: ");
        printMove(bestMove);

        makeMove(board,bestMove);
    }

    if (side == 1) {
        Move bestMove = {0};

        search(board,plies,&bestMove,-999999,999999);
        printf("Engine: ");
        printMove(bestMove);

        makeMove(board,bestMove);

        Move moveArray[256] = {0};
        int moveCount = moves(board,moveArray);

        for (int i = 0; i < moveCount; i++) {
            if (isMoveLegal(board,moveArray[i]) == false) {
                for (int j = i; j < moveCount - 1; j++) {
                    moveArray[j] = moveArray[j + 1];
                }
                moveCount--;
                continue;
            }
        }

        printf("Format your move like square1square2promotion, which square1 moves to square2 and promotion is a pawn promoting if it can, if it cant dont put anything here.\n");

        char moveIn[14];

        if (fgets(moveIn, sizeof(moveIn), stdin) == NULL) return;
        moveIn[strcspn(moveIn, "\n")] = '\0';

        Move move;

        int error = inputMove(moveArray,&move,moveIn,moveCount);

        while (error == -1) {
            printf("This move wasnt found, make sure you formatted it correctly, put the correct flag, and it is legal. ");

            if (fgets(moveIn, sizeof(moveIn), stdin) == NULL) return;
            moveIn[strcspn(moveIn, "\n")] = '\0';

            error = inputMove(moveArray,&move,moveIn,moveCount);
        }

        makeMove(board,move);
    }
}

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