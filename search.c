#include "search.h"

Entry *transpositionTable = NULL;

int search(Board *board, int depth, int ply, Move *outBestMove, int alpha, int beta) {
    if (depth == 0) return evaluate(board);

    int olderalpha = alpha;
    uint64_t hashNum = board->hash;
    Entry *entry = &transpositionTable[hashNum & (transpositionEntries-1)];
    Move transpositionTableMove = {0};

    if (entry->hash == hashNum && entry->type != EMPTY) {
        transpositionTableMove = entry->bestMove;

        if (ply > 0 && entry->depth >= depth) {
            if (entry->type == EXACT) {
                return entry -> score;
            }
            if (entry->type == UPPERBOUND && entry->score <= alpha) {
                return entry->score;
            }
            if (entry->type == LOWERBOUND && entry->score >= beta) {
                return entry->score;
            }
        }
    }

    if (depth == 0) {
        int evalScore = evaluate(board);
        if (entry->hash != hashNum || entry->depth == 0) {
            entry->hash = hashNum;
            entry->bestMove = (Move){0};
            entry->score = evalScore;
            entry->depth = 0;
            entry->type = EXACT;
        }
        return evalScore;
    }

    Move moveArray[256];
    int numberOfMoves = reorderedMoves(board,moveArray,ply,transpositionTableMove);

    if (transpositionTableMove.from != transpositionTableMove.to) {
        for (int i = 1; i < numberOfMoves; i++) {
            if (moveArray[i].from == transpositionTableMove.from &&
                moveArray[i].to == transpositionTableMove.to) {
                Move first = moveArray[0];
                moveArray[0] = moveArray[i];
                moveArray[i] = first;
                break;
            }
        }
    }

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
            return -99999999 + ply;
        }
        return 0;
    }

    if (entry->type == EMPTY || entry->hash != hashNum || depth >= entry->depth) {
        entry->hash = hashNum;
        entry->bestMove = bestMove;
        entry->score = bestScore;
        entry->depth = depth;

        if (bestScore <= olderalpha) {
            entry->type = UPPERBOUND;
        } else if (bestScore >= beta) {
            entry->type = LOWERBOUND;
        } else {
            entry->type = EXACT;
        }
    }

    if (outBestMove != NULL) {
        *outBestMove = bestMove;
    }

    return bestScore;
}

int betterSearch(Board *board, int maxDepth, Move *outBestMove) {
    int bestScore = 0;
    for (int currentDepth = 1; currentDepth <= maxDepth; currentDepth++) {
        bestScore = search(board, currentDepth, 0, outBestMove, -999999999, 999999999);
    }
    return bestScore;
}