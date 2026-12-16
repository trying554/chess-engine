#include "setups.h"

uint64_t knightMoveLookup[64];
uint64_t kingMoveLookup[64];
uint64_t pawnMoveLookup[2][64];
uint64_t pawnCaptureLookup[2][64];

int boardInitializer(Board *board) {
    board->bitboards[0] = 0x000000000000ff00ULL;
    board->bitboards[1] = 0x0000000000000081ULL;
    board->bitboards[2] = 0x0000000000000042ULL;
    board->bitboards[3] = 0x0000000000000024ULL;
    board->bitboards[4] = 0x0000000000000008ULL;
    board->bitboards[5] = 0x0000000000000010ULL;

    board->bitboards[6] = 0x00ff000000000000ULL;
    board->bitboards[7] = 0x8100000000000000ULL;
    board->bitboards[8] = 0x4200000000000000ULL;
    board->bitboards[9] = 0x2400000000000000ULL;
    board->bitboards[10] = 0x0800000000000000ULL;
    board->bitboards[11] = 0x1000000000000000ULL;

    board->occupants[0] = 0x000000000000FFFFULL;
    board->occupants[1] = 0xFFFF000000000000ULL;
    board->occupants[2] = 0xFFFF00000000FFFFULL;

    board->sidePlaying = white;
    board->castleRights = 0x0F;
    board->enPassant = 0x00;

    return 0;
}

int lookupTables() {

    for (int square = 0; square < 64; square++) {
        uint64_t bitboard = 1ULL << square;
        uint64_t moves = 0ULL;

        moves |= (bitboard << 6) & 0x3f3f3f3f3f3f3f3fULL;
        moves |= (bitboard << 10) & 0xfcfcfcfcfcfcfcfcULL;
        moves |= (bitboard << 15) & 0x7f7f7f7f7f7f7f7fULL;
        moves |= (bitboard << 17) & 0xfefefefefefefefeULL;

        moves |= (bitboard >> 6) & 0xfcfcfcfcfcfcfcfcULL;
        moves |= (bitboard >> 10) & 0x3f3f3f3f3f3f3f3fULL;
        moves |= (bitboard >> 15) & 0xfefefefefefefefeULL;
        moves |= (bitboard >> 17) & 0x7f7f7f7f7f7f7f7fULL;

        knightMoveLookup[square] = moves;

        moves = 0ULL;

        moves |= (bitboard << 1) & 0xfefefefefefefefeULL;
        moves |= (bitboard << 7) & 0x7f7f7f7f7f7f7f7fULL;
        moves |= (bitboard << 8);
        moves |= (bitboard << 9) & 0xfefefefefefefefeULL;

        moves |= (bitboard >> 1) & 0x7f7f7f7f7f7f7f7fULL;
        moves |= (bitboard >> 7) & 0xfefefefefefefefeULL;
        moves |= (bitboard >> 8);
        moves |= (bitboard >> 9) & 0x7f7f7f7f7f7f7f7fULL;

        kingMoveLookup[square] = moves;

        moves = 0ULL;

        moves |= (bitboard << 8);

        if (bitboard & 0x000000000000FF00ULL) {
            moves |= (bitboard << 16);
        }

        pawnMoveLookup[white][square] = moves;

        moves = 0ULL;

        moves |= (bitboard << 7) & 0x7f7f7f7f7f7f7f7fULL;
        moves |= (bitboard << 9) & 0xfefefefefefefefeULL;

        pawnCaptureLookup[white][square] = moves;

        moves = 0ULL;

        moves |= (bitboard >> 8);

        if (bitboard & 0x00FF000000000000ULL) {
            moves |= (bitboard >> 16);
        }

        pawnMoveLookup[black][square] = moves;

        moves = 0ULL;

        moves |= (bitboard >> 7) & 0x7f7f7f7f7f7f7f7fULL;
        moves |= (bitboard >> 9) & 0xfefefefefefefefeULL;

        pawnCaptureLookup[black][square] = moves;
    }

    return 0;
}