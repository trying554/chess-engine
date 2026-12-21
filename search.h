#pragma once

#include "eval.h"

int search(Board *board, int depth,int ply, Move *outBestMove, int alpha, int beta);