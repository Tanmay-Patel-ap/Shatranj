#include "King.h"
#include "Board.h"

std::vector<Move> King::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static const std::vector<std::pair<int, int>> offsets = {
        {-1, -1}, {-1, 0}, {-1, 1},
        {0, -1},           {0, 1},
        {1, -1},  {1, 0},  {1, 1}
    };

    std::vector<Move> moves;
    moves.reserve(8);
    addStepMoves(board, row, col, offsets, moves);
    return moves;
}
