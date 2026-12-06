#pragma once

#include "Board.h"

class Bot {
public:
    static constexpr int INFINITY_SCORE = 1000000;

    static int evaluateBoard(const Board& board);
    static int getMaterialAdvantage(const Board& board);
    static int minimaxAlphaBeta(Board& board, int depth, int alpha, int beta, bool isMaximizing);
    static Move getBestMove(Board& board, Color botColor, int depth);
};
