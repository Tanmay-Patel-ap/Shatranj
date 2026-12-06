#include "Bishop.h"
#include "Board.h"
#include <iterator>

std::vector<Move> Bishop::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static constexpr GridOffset directions[] = {
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };

    std::vector<Move> moves;
    moves.reserve(13);
    addSlidingMoves(board, row, col, directions, std::size(directions), moves);
    return moves;
}
