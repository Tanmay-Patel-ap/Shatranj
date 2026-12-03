#include "Knight.h"
#include "Board.h"

std::vector<Move> Knight::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static const std::vector<std::pair<int, int>> offsets = {
        {2, 1},  {2, -1}, {-2, 1}, {-2, -1},
        {1, 2},  {1, -2}, {-1, 2}, {-1, -2}
    };

    std::vector<Move> moves;
    moves.reserve(8);
    addStepMoves(board, row, col, offsets, moves);
    return moves;
}
