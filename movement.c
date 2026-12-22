#include "movement.h"

int moves(Board *board, Move *moveArray) {
    int numberOfMoves = 0;

    int side = board->sidePlaying;
    int offset = side * 6;

    uint64_t knights = board->bitboards[2 + offset];
    uint64_t king = board->bitboards[5 + offset];
    uint64_t pawns = board->bitboards[offset];
    uint64_t rooks = board->bitboards[1 + offset];
    uint64_t bishops = board->bitboards[3 + offset];
    uint64_t queens = board->bitboards[4 + offset];

    uint64_t ownPieces = board->occupants[side];
    uint64_t enemyPieces = board->occupants[side ^ 1];
    uint64_t allPieces = board->occupants[2];

    int square = __builtin_ctzll(king);

    uint8_t bottom = (uint8_t)allPieces;
    uint8_t top = (uint8_t)(allPieces >> 56); 

    uint8_t allPiecesOfTopAndBottomRankForPlaying = side ? top : bottom;

    uint8_t castleR = 0b11000000&((board->castleRights)<<(side ? 2 : 0));

    if (castleR) {
        if (castleR & 0b10000000 && !(allPiecesOfTopAndBottomRankForPlaying & 0x60)) {
            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = square+2;
            moveArray[numberOfMoves].flags = castleK;

            numberOfMoves++;
        }

        if (castleR & 0b01000000 && !(allPiecesOfTopAndBottomRankForPlaying & 0x0E)) {
            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = square-2;
            moveArray[numberOfMoves].flags = castleQ;

            numberOfMoves++;
        }
    }

    while (queens) {
        int square = __builtin_ctzll(queens);
        uint64_t index = _pext_u64(allPieces,bishopLookupMasks[square]);
        uint64_t moves = ~ownPieces&bishopLookup[bishopLookupLocater[square]+index];

        index = _pext_u64(allPieces,rookLookupMasks[square]);
        moves |= ~ownPieces&rookLookup[rookLookupLocater[square]+index];

        while (moves) {
            int numToSquare = __builtin_ctzll(moves);

            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = numToSquare;
            moveArray[numberOfMoves].flags = none;

            numberOfMoves++;

            moves &= moves - 1;
        }

        queens &= queens - 1;
    }

    while (bishops) {
        int square = __builtin_ctzll(bishops);
        uint64_t index = _pext_u64(allPieces,bishopLookupMasks[square]);
        uint64_t moves = ~ownPieces&bishopLookup[bishopLookupLocater[square]+index];

        while (moves) {
            int numToSquare = __builtin_ctzll(moves);

            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = numToSquare;
            moveArray[numberOfMoves].flags = none;

            numberOfMoves++;

            moves &= moves - 1;
        }

        bishops &= bishops - 1;
    }

    while (knights) {
        int square = __builtin_ctzll(knights);
        uint64_t moves = ~ownPieces&knightMoveLookup[square];

        while (moves) {
            int numToSquare = __builtin_ctzll(moves);

            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = numToSquare;
            moveArray[numberOfMoves].flags = none;

            numberOfMoves++;

            moves &= moves -1;
        }

        knights &= knights-1;
    }

    while (pawns) {
        uint64_t bitboardpawn = pawns & -pawns;
        int square = __builtin_ctzll(bitboardpawn);
        uint64_t forward = side?bitboardpawn>>8&~allPieces:bitboardpawn<<8&~allPieces;
        uint64_t forwardDouble = side?(forward&0x0000ff0000000000ULL)>>8&~allPieces:(forward&0x0000000000ff0000ULL)<<8&~allPieces;
        uint64_t attacks = side? (((bitboardpawn & 0xfefefefefefefefeULL) >> 9) | ((bitboardpawn & 0x7f7f7f7f7f7f7f7fULL) >> 7))
    : (((bitboardpawn & 0xfefefefefefefefeULL) << 7) | ((bitboardpawn & 0x7f7f7f7f7f7f7f7fULL) << 9));
        uint64_t captures = attacks & enemyPieces;

        uint64_t moves = forward | captures | forwardDouble;
        uint64_t promo = !side ? moves & 0xFF00000000000000ULL : moves & 0x00000000000000FFULL;
        uint64_t nonpromo = moves & ~promo;

        if (board->enPassant > 0) {
            uint8_t sqr = !side ? (39 + board->enPassant) : (15 + board->enPassant);
            
            if (attacks & (1ULL << sqr)) {
                moveArray[numberOfMoves].from = square;
                moveArray[numberOfMoves].to = sqr;
                moveArray[numberOfMoves].flags = enPassant;
                numberOfMoves++;
            }
        }

        while (promo) {
            int numToSquare = __builtin_ctzll(promo);

            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = numToSquare;
            moveArray[numberOfMoves].flags = queen;
            numberOfMoves++;

            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = numToSquare;
            moveArray[numberOfMoves].flags = rook;
            numberOfMoves++;

            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = numToSquare;
            moveArray[numberOfMoves].flags = bishop;
            numberOfMoves++;

            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = numToSquare;
            moveArray[numberOfMoves].flags = knight;
            numberOfMoves++;

            promo &= promo -1;
        }

        while (nonpromo) {
            int numToSquare = __builtin_ctzll(nonpromo);

            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = numToSquare;
            moveArray[numberOfMoves].flags = none;

            numberOfMoves++;

            nonpromo &= nonpromo -1;
        }

        pawns &= pawns-1;
    }

    while (rooks) {
        int square = __builtin_ctzll(rooks);
        uint64_t index = _pext_u64(allPieces,rookLookupMasks[square]);
        uint64_t moves = ~ownPieces&rookLookup[rookLookupLocater[square]+index];

        while (moves) {
            int numToSquare = __builtin_ctzll(moves);

            moveArray[numberOfMoves].from = square;
            moveArray[numberOfMoves].to = numToSquare;
            moveArray[numberOfMoves].flags = none;

            numberOfMoves++;

            moves &= moves - 1;
        }

        rooks &= rooks - 1;
    }

    uint64_t moves = ~ownPieces&kingMoveLookup[square];

    while (moves) {
        int numToSquare = __builtin_ctzll(moves);

        moveArray[numberOfMoves].from = square;
        moveArray[numberOfMoves].to = numToSquare;
        moveArray[numberOfMoves].flags = none;

        numberOfMoves++;

        moves &= moves -1;
    }

    return numberOfMoves;
}

uint64_t hash(Board *board) {
    uint64_t hashNumber = 0ULL;

    int side = board->sidePlaying;

    for (int i = 0; i < 12; i++) {
        uint64_t bitboard = board->bitboards[i];
        while (bitboard) {
            int square = __builtin_ctzll(bitboard);
            hashNumber^= hashNumbers[i*64+square];
            bitboard &= bitboard - 1;
        }
    }

    hashNumber ^= hashNumbers[(board->castleRights>>4) + 768];

    if (side) {
        hashNumber ^= hashNumbers[784];
    }

    hashNumber ^= hashNumbers[785+board->enPassant];

    return hashNumber;
}

int pieceValue[6] = {100, 500, 320, 330, 900, 20000};

Move goodMoves[64][2]; 

static inline int getPiece(Board *board, int sqr, int offset) {
    uint64_t bitboardSquare = 1ULL << sqr;

    return ((board->bitboards[1 + offset] & bitboardSquare) != 0) * 1 | ((board->bitboards[2 + offset] & bitboardSquare) != 0) * 2 | ((board->bitboards[3 + offset] & bitboardSquare) != 0) * 3 | ((board->bitboards[4 + offset] & bitboardSquare) != 0) * 4 | ((board->bitboards[5 + offset] & bitboardSquare) != 0) * 5;
}

static inline void scoreMoves(Board *board, Move *moveArray, int *scores, int count, int ply, Move transpositionTableMove) {
    int side = board->sidePlaying;
    int ownOffset = side * 6;
    int enemyOffset = (side ^ 1) * 6;
    uint64_t enemyPieces = board->occupants[side ^ 1];

    for (int i = 0; i < count; i++) {
        Move moves = moveArray[i];

        if (transpositionTableMove.from!= transpositionTableMove.to && moves.from == transpositionTableMove.from && moves.to == transpositionTableMove.to && moves.flags == transpositionTableMove.flags) {
            scores[i] = 30000;
            continue;
        }

        uint64_t toBit = 1ULL << moves.to;

        if ((enemyPieces & toBit) || moves.flags == enPassant) {
            int attacker = getPiece(board, moves.from, ownOffset);
            int victim = (moves.flags == enPassant) ? 0 : getPiece(board, moves.to, enemyOffset);
            
            scores[i] = 10000 + (pieceValue[victim] * 10) - pieceValue[attacker];
        } else if (moves.flags == queen || moves.flags == rook || moves.flags == bishop || moves.flags == knight) {
            scores[i] = (moves.flags == queen) ? 9500 : 8500;
        } else {
            if (moves.from == goodMoves[ply][0].from && moves.to == goodMoves[ply][0].to) {
                scores[i] = 8000;
            } else if (moves.from == goodMoves[ply][1].from && moves.to == goodMoves[ply][1].to) {
                scores[i] = 7000;
            } else {
                scores[i] = 0; 
            }
        }
    }
}

int reorderedMoves(Board *board, Move *moveArray, int ply, Move transpositionTableMove) {
    int scores[256];
    int numberOfMoves = moves(board,moveArray);

    scoreMoves(board, moveArray, scores, numberOfMoves, ply,transpositionTableMove);

    for (int i = 0; i < numberOfMoves - 1; i++) {
        int bestIndex = i;
        int bestScore = scores[i];

        for (int j = i + 1; j < numberOfMoves; j++) {
            if (scores[j] > bestScore) {
                bestScore = scores[j];
                bestIndex = j;
            }
        }

        if (bestIndex != i) {
            Move move = moveArray[i];
            moveArray[i] = moveArray[bestIndex];
            moveArray[bestIndex] = move;

            int score = scores[i];
            scores[i] = scores[bestIndex];
            scores[bestIndex] = score;
        }
    }

    return numberOfMoves;
}

int makeMove(Board *board, Move move) {
    if (board->bitboards[5] == 0 || board->bitboards[11] == 0) return -1;

    int side = board->sidePlaying;
    int offset = side * 6;

    int from = move.from;
    int to = move.to;
    Flags flags = move.flags;

    board->hash ^= hashNumbers[(board->castleRights >> 4) + 768];
    board->hash ^= hashNumbers[785 + board->enPassant];

    uint64_t mask = 1ULL << from;
    int fromBoard = -1;

    for (int piece = 0; piece < 6; piece++) {
        if (board->bitboards[piece + offset] & mask) {
            fromBoard = piece;
            break;
        }
    }

    mask = 1ULL << to;
    int attackBoard = -1;

    for (int piece = 0; piece < 6; piece++) {
        if (board->bitboards[piece + (offset ^ 6)] & mask) {
            attackBoard = piece;
            break;
        }
    }

    int toBoard = fromBoard;

    if (flags <= queen) {
        toBoard = flags+1;
    }

    board->hash ^= hashNumbers[(fromBoard + offset) * 64 + from];
    board->hash ^= hashNumbers[(toBoard + offset) * 64 + to];

    board->bitboards[fromBoard + offset] &= ~(1ULL << from);
    board->occupants[side] &= ~(1ULL << from);

    board->bitboards[toBoard + offset] |= (1ULL << to);
    board->occupants[side] |= (1ULL << to);

    board->enPassant = 0;

    if (attackBoard != -1) {
        board->hash ^= hashNumbers[(attackBoard + (offset ^ 6)) * 64 + to];

        board->bitboards[attackBoard + (offset ^ 6)] &= ~(1ULL << to);
        board->occupants[side ^ 1] &= ~(1ULL << to);

        if (attackBoard == 1) {
            int other = side ^ 1;
            int x = to % 8;
            int y = to / 8;
            
            if ((x == 0 || x == 7) && y == 7 * other) {
                board->castleRights &= ~(0b01000000U << (x == 7) >> (2 * other));
            }
        }
    }

    if (flags == enPassant) {
        int sqr = to + (side ? 8 : -8);
        uint64_t mask = ~(1ULL << sqr);

        board->hash ^= hashNumbers[(toBoard + (offset ^ 6)) * 64 + sqr];

        board->bitboards[toBoard + (offset ^ 6)] &= mask;
        board->occupants[side ^ 1] &= mask;
    }

    if (fromBoard == 0) {
        if (abs(to - from) == 16) {
            int x = to % 8;

            board->enPassant = x+1;
        }
    }

    if (flags == castleK) {
        int from = side*56+7;
        int to = from-2;

        board->hash ^= hashNumbers[(1 + offset) * 64 + from];
        board->hash ^= hashNumbers[(1 + offset) * 64 + to];

        board->bitboards[1 + offset] &= ~(1ULL << from);
        board->occupants[side] &= ~(1ULL << from);

        board->bitboards[1 + offset] |= (1ULL << to);
        board->occupants[side] |= (1ULL << to);
    }

    if (flags == castleQ) {
        int from = side*56;
        int to = from+3;

        board->hash ^= hashNumbers[(1 + offset) * 64 + from];
        board->hash ^= hashNumbers[(1 + offset) * 64 + to];

        board->bitboards[1 + offset] &= ~(1ULL << from);
        board->occupants[side] &= ~(1ULL << from);

        board->bitboards[1 + offset] |= (1ULL << to);
        board->occupants[side] |= (1ULL << to);
    }

    if (fromBoard == 5) {
        board->castleRights &= ~(0b11000000U>>(2*side));
    }

    if (fromBoard == 1) {
        int x = from % 8;
        int y = from / 8;

        if ((x == 0 || x == 7) && y == 7 * side) {
            board->castleRights &= ~(0b01000000U << (x == 7) >> (2 * side));
        }
    }

    board->occupants[2] = board->occupants[0] | board->occupants[1];

    board->sidePlaying ^= 1;

    board->hash ^= hashNumbers[(board->castleRights >> 4) + 768];
    board->hash ^= hashNumbers[785 + board->enPassant];
    board->hash ^= hashNumbers[784];

    return 0;
}

bool isMoveLegal(Board *board, Move move) {
    Board boardCopy = *board;
    Move moveArray[256];

    if (move.flags == castleK || move.flags == castleQ) {
        Move moveArrayForCastling[256];
        boardCopy.sidePlaying = !boardCopy.sidePlaying;
        int castleMoveCount = moves(&boardCopy,moveArrayForCastling);
        boardCopy.sidePlaying = !boardCopy.sidePlaying;

        uint64_t king = board->bitboards[5 + boardCopy.sidePlaying*6];
        int kingSquareCastle = __builtin_ctzll(king);
        int otherSquare = move.flags == castleK ? kingSquareCastle+1 : kingSquareCastle-1;

        for (int i = 0; i < castleMoveCount; i++) {
            if (moveArrayForCastling[i].to == kingSquareCastle || moveArrayForCastling[i].to == otherSquare) {
                return false;
            }
        }
    }

    int side = board->sidePlaying; 

    makeMove(&boardCopy,move);

    uint64_t king = boardCopy.bitboards[5 + side*6];
    int kingSquare = __builtin_ctzll(king);

    int count = moves(&boardCopy,moveArray);

    for (int i = 0; i < count; i++) {
        if (moveArray[i].to == kingSquare) {
            return false;
        }
    }
    return true;
}

bool isKingInCheck(Board *board) {
    Board boardCopy = *board;
    Move moveArray[256];

    int side = board->sidePlaying;

    boardCopy.sidePlaying = !side;

    uint64_t king = board->bitboards[5 + side*6];
    int kingSquare = __builtin_ctzll(king);

    int count = moves(&boardCopy,moveArray);

    for (int i = 0; i < count; i++) {
        if (moveArray[i].to == kingSquare) {
            return true;
        }
    }
    return false;
}