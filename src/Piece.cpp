#include "Piece.h"
#include "Board.h"

void Piece::addStepMoves(const Board& board,
                         int row,
                         int col,
                         const std::vector<std::pair<int, int>>& offsets,
                         std::vector<Move>& moves) const {
    for (const auto& [dr, dc] : offsets) {
        const int nr = row + dr;
        const int nc = col + dc;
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
                            const std::vector<std::pair<int, int>>& directions,
                            std::vector<Move>& moves) const {
    for (const auto& [dr, dc] : directions) {
        int nr = row + dr;
        int nc = col + dc;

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
            nr += dr;
            nc += dc;
        }
    }
}
