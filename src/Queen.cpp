#include "Queen.h"
#include "Board.h"
#include <iterator>

std::vector<Move> Queen::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static constexpr GridOffset directions[] = {
        {1, 0}, {-1, 0}, {0, 1},  {0, -1},
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };

    std::vector<Move> moves;
    moves.reserve(27);
    addSlidingMoves(board, row, col, directions, std::size(directions), moves);
    return moves;
}
