#include "Piece.h"
#include "Board.h"

void Piece::addStepMoves(const Board& board,
                         int row,
                         int col,
                         const GridOffset* offsets,
                         std::size_t count,
                         std::vector<Move>& moves) const {
    for (std::size_t i = 0; i < count; ++i) {
        const int nr = row + offsets[i].dr;
        const int nc = col + offsets[i].dc;
        if (!board.isInside(nr, nc)) {
            continue;
        }
        const auto target = board.getPiece(nr, nc);
        if (!target || target->getColor() != pieceColor) {
            moves.emplace_back(row, col, nr, nc);
        }
    }
}

void Piece::addSlidingMoves(const Board& board,
                            int row,
                            int col,
                            const GridOffset* directions,
                            std::size_t count,
                            std::vector<Move>& moves) const {
    for (std::size_t i = 0; i < count; ++i) {
        int nr = row + directions[i].dr;
        int nc = col + directions[i].dc;

        while (board.isInside(nr, nc)) {
            const auto target = board.getPiece(nr, nc);
            if (!target) {
                moves.emplace_back(row, col, nr, nc);
            } else {
                if (target->getColor() != pieceColor) {
                    moves.emplace_back(row, col, nr, nc);
                }
                break;
            }
            nr += directions[i].dr;
            nc += directions[i].dc;
        }
    }
}
