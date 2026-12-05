#include "Queen.h"
#include "Board.h"

std::vector<Move> Queen::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static constexpr std::array<GridOffset, 8> directions = {{
        {1, 0}, {-1, 0}, {0, 1},  {0, -1},
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    }};

    std::vector<Move> moves;
    moves.reserve(27);
    addSlidingMoves(board, row, col, directions, moves);
    return moves;
}
