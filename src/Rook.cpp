#include "Rook.h"
#include "Board.h"

std::vector<Move> Rook::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static constexpr std::array<GridOffset, 4> directions = {{
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    }};

    std::vector<Move> moves;
    moves.reserve(14);
    addSlidingMoves(board, row, col, directions, moves);
    return moves;
}
