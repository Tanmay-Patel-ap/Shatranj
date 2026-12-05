#pragma once

#include "Board.h"

class Bot {
public:
    static int evaluateBoard(const Board& board);
    static int getMaterialAdvantage(const Board& board);
};
