#include "search.h"

int search(Board *board, int depth, Move *outBestMove) {
    if (depth == 0) return evaluate(board);
    Move moveArray[256];

    int numberOfMoves = moves(board,moveArray);
    int legalMoves = 0;

    Move bestMove = {0};
    int bestScore = -999999;

    for (int i = 0; i<numberOfMoves; i++) {
        Board boardCopy = *board;

        if (isMoveLegal(&boardCopy,moveArray[i]) == false) {
            continue;
        }

        legalMoves++;

        makeMove(&boardCopy,moveArray[i]);

        int score = -search(&boardCopy, depth - 1, NULL);

        if (score > bestScore) {
            bestMove = moveArray[i];
            bestScore = score;
        }
    }

    if (legalMoves == 0) {
        if (isKingInCheck(board)) {
            return -9999999999 - depth;
        }
        return 0;
    }

    if (outBestMove != NULL) {
        *outBestMove = bestMove;
    }

    return bestScore;
}