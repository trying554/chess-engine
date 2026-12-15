#include <stdint.h>

typedef enum {
    white,
    black
} color;

typedef struct {
    uint64_t bitboards[12];
    color sidePlaying;
    uint8_t castleRights;
} Board;

int boardInitializer(Board *board) {
    board->bitboards[0] = 0x000000000000ff00;
    board->bitboards[1] = 0x0000000000000081;
    board->bitboards[2] = 0x0000000000000042;
    board->bitboards[3] = 0x0000000000000024;
    board->bitboards[4] = 0x0000000000000008;
    board->bitboards[5] = 0x0000000000000010;

    board->bitboards[6] = 0x00ff000000000000;
    board->bitboards[7] = 0x8100000000000000;
    board->bitboards[8] = 0x4200000000000000;
    board->bitboards[9] = 0x2400000000000000;
    board->bitboards[10] = 0x0800000000000000;
    board->bitboards[11] = 0x1000000000000000;

    board->sidePlaying = white;
    board->castleRights = 0x0F;
}