#include "Knight.h"
#include "Board.h"
#include <iterator>

std::vector<Move> Knight::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static constexpr GridOffset offsets[] = {
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
    };

    std::vector<Move> moves;
    moves.reserve(8);
    addStepMoves(board, row, col, offsets, std::size(offsets), moves);
    return moves;
}
