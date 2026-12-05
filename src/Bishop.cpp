#include "Bishop.h"
#include "Board.h"

std::vector<Move> Bishop::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static constexpr std::array<GridOffset, 4> directions = {{
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    }};

    std::vector<Move> moves;
    moves.reserve(13);
    addSlidingMoves(board, row, col, directions, moves);
    return moves;
}
