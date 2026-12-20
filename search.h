#pragma once

#include "movement.h"
#include "eval.h"

int search(Board *board, int depth, Move *outBestMove, int alpha, int beta);