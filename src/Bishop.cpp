#include "Bishop.h"
#include "Board.h"

std::vector<Move> Bishop::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static const std::vector<std::pair<int, int>> directions = {
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };

    std::vector<Move> moves;
    addSlidingMoves(board, row, col, directions, moves);
    return moves;
}
