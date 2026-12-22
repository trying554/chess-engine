#include "setups.h"

uint64_t knightMoveLookup[64];
uint64_t kingMoveLookup[64];

uint64_t rookLookup[102400];
uint64_t rookLookupLocater[64];
uint64_t rookLookupMasks[64];

uint64_t bishopLookup[5248];
uint64_t bishopLookupLocater[64];
uint64_t bishopLookupMasks[64];

uint64_t hashNumbers[794];

uint64_t seed = 3652325ULL;

void hashValueInit() {
    for (int i = 0; i < 794; i++) {
        uint64_t number = seed;
        number ^= number >> 12;
        number ^= number << 25;
        number ^= number >> 27;
        seed = number;

        hashNumbers[i] = number * 0b0101001100010100101101000010101001010011000101001011010000101011;
    }
}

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
    board->castleRights = 0xF0;
    board->enPassant = 0x00;

    return 0;
}

int lookupTables() {
    int previousIforRook = 0;
    int previousIforBishop = 0;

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

        bishopLookupLocater[square] = previousIforBishop;

        int x = square % 8;
        int y = square / 8;

        for (int i = 1; i<7-y && i<7-x; i++) {
            bishopLookupMasks[square] |= 1ULL << ((y+i)*8+(x+i));
        }

        for (int i = 1; i<7-y && i<x; i++) {
            bishopLookupMasks[square] |= 1ULL << ((y+i)*8+(x-i));
        }

        for (int i = 1; i<y && i<7-x; i++) {
            bishopLookupMasks[square] |= 1ULL << ((y-i)*8+(x+i));
        }

        for (int i = 1; i<y && i<x; i++) {
            bishopLookupMasks[square] |= 1ULL << ((y-i)*8+(x-i));
        }

        for (int j = 0; ;j++) {
            uint64_t board = _pdep_u64(j,bishopLookupMasks[square]);

            for (int i = 1; i<8-y && i<8-x; i++) {
                bishopLookup[bishopLookupLocater[square]+j] |= 1ULL << ((y+i)*8+(x+i));
                if ((1ULL << ((y+i)*8+(x+i))) & board) break;
            }

            for (int i = 1; i<8-y && i<=x; i++) {
                bishopLookup[bishopLookupLocater[square]+j] |= 1ULL << ((y+i)*8+(x-i));
                if ((1ULL << ((y+i)*8+(x-i))) & board) break;
            }

            for (int i = 1; i<=y && i<8-x; i++) {
                bishopLookup[bishopLookupLocater[square]+j] |= 1ULL << ((y-i)*8+(x+i));
                if ((1ULL << ((y-i)*8+(x+i))) & board) break;
            }

            for (int i = 1; i<=y && i<=x; i++) {
                bishopLookup[bishopLookupLocater[square]+j] |= 1ULL << ((y-i)*8+(x-i));
                if ((1ULL << ((y-i)*8+(x-i))) & board) break;
            }

            if (board == bishopLookupMasks[square]) {
                previousIforBishop += j+1;
                break;
            }
        }

        rookLookupLocater[square] = previousIforRook;

        x = square % 8;
        y = square / 8;

        for (int i = y+1; i<7; i++) {
            rookLookupMasks[square] |= 1ULL << (i*8+x);
        }

        for (int i = y-1; i>0; i--) {
            rookLookupMasks[square] |= 1ULL << (i*8+x);
        }

        for (int i = x+1; i<7; i++) {
            rookLookupMasks[square] |= 1ULL << (y*8+i);
        }

        for (int i = x-1; i>0; i--) {
            rookLookupMasks[square] |= 1ULL << (y*8+i);
        }

        for (int j = 0; ;j++) {
            uint64_t board = _pdep_u64(j,rookLookupMasks[square]);

            for (int i = y+1; i<8; i++) {
                rookLookup[rookLookupLocater[square]+j] |= 1ULL << (i*8+x);
                if ((1ULL << (i*8+x)) & board) break;
            }

            for (int i = y-1; i>=0; i--) {
                rookLookup[rookLookupLocater[square]+j] |= 1ULL << (i*8+x);
                if ((1ULL << (i*8+x)) & board) break;
            }

            for (int i = x+1; i<8; i++) {
                rookLookup[rookLookupLocater[square]+j] |= 1ULL << (y*8+i);
                if ((1ULL << (y*8+i)) & board) break;
            }

            for (int i = x-1; i>=0; i--) {
                rookLookup[rookLookupLocater[square]+j] |= 1ULL << (y*8+i);
                if ((1ULL << (y*8+i)) & board) break;
            }

            if (board == rookLookupMasks[square]) {
                previousIforRook += j+1;
                break;
            }
        }
    }

    return 0;
}