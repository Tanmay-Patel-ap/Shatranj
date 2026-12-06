#include "Rook.h"
#include "Board.h"
#include <iterator>

std::vector<Move> Rook::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static constexpr GridOffset directions[] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };

    std::vector<Move> moves;
    moves.reserve(14);
    addSlidingMoves(board, row, col, directions, std::size(directions), moves);
    return moves;
}
