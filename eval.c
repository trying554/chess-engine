#include "eval.h"

int evaluate(Board *board) {
    int score = 0;

    int side = board->sidePlaying;
    int offset = side * 6;
    int eside = !board->sidePlaying;
    int eoffset = eside * 6;

    uint64_t knights = board->bitboards[2 + offset];
    uint64_t king = board->bitboards[5 + offset];
    uint64_t pawns = board->bitboards[offset];
    uint64_t rooks = board->bitboards[1 + offset];
    uint64_t bishops = board->bitboards[3 + offset];
    uint64_t queens = board->bitboards[4 + offset];

    uint64_t eknights = board->bitboards[2 + eoffset];
    uint64_t eking = board->bitboards[5 + eoffset];
    uint64_t epawns = board->bitboards[eoffset];
    uint64_t erooks = board->bitboards[1 + eoffset];
    uint64_t ebishops = board->bitboards[3 + eoffset];
    uint64_t equeens = board->bitboards[4 + eoffset];

    int ownMaterial = __builtin_popcountll(epawns) + __builtin_popcountll(eknights) * 3 + __builtin_popcountll(ebishops) * 3 + __builtin_popcountll(erooks) * 5 + __builtin_popcountll(equeens) * 9 + __builtin_popcountll(eking) * 99999999;
    int enemyMaterial = __builtin_popcountll(pawns) + __builtin_popcountll(knights) * 3 + __builtin_popcountll(bishops) * 3 + __builtin_popcountll(rooks) * 5 + __builtin_popcountll(queens) * 9 + __builtin_popcountll(king) * 99999999;

    score += ownMaterial-enemyMaterial;

    return score;
}