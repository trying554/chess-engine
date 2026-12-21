#include "search.h"

int search(Board *board, int depth, int ply, Move *outBestMove, int alpha, int beta) {
    if (depth == 0) return evaluate(board);
    Move moveArray[256];

    int numberOfMoves = reorderedMoves(board,moveArray,ply);
    int legalMoves = 0;

    Move bestMove = {0};
    int bestScore = -999999999;

    for (int i = 0; i<numberOfMoves; i++) {
        Board boardCopy = *board;

        if (isMoveLegal(&boardCopy,moveArray[i]) == false) {
            continue;
        }

        legalMoves++;

        makeMove(&boardCopy,moveArray[i]);

        int score = -search(&boardCopy, depth - 1,ply+1, NULL,-beta,-alpha);

        if (score > bestScore) {
            bestMove = moveArray[i];
            bestScore = score;
        }

        if (score > alpha) {
            alpha = score;
        }

        if (alpha >= beta) {
            break;
        }
    }

    if (legalMoves == 0) {
        if (isKingInCheck(board)) {
            return -99999999 - depth;
        }
        return 0;
    }

    if (outBestMove != NULL) {
        *outBestMove = bestMove;
    }

    return bestScore;
}