#include "Pawn.h"
#include "Board.h"

namespace {

void appendPawnMove(std::vector<Move>& moves, int fromRow, int fromCol, int toRow, int toCol, int promoRow) {
    if (toRow == promoRow) {
        for (char promo : {'Q', 'R', 'B', 'N'}) {
            moves.emplace_back(fromRow, fromCol, toRow, toCol, promo);
        }
    } else {
        moves.emplace_back(fromRow, fromCol, toRow, toCol);
    }
}

}

std::vector<Move> Pawn::getPseudoLegalMoves(const Board& board, int row, int col) const {
    std::vector<Move> moves;
    const int dir = (pieceColor == Color::White) ? -1 : 1;
    const int startRow = (pieceColor == Color::White) ? 6 : 1;
    const int promoRow = (pieceColor == Color::White) ? 0 : 7;

    const int nr = row + dir;
    if (board.isInside(nr, col) && board.isEmpty(nr, col)) {
        appendPawnMove(moves, row, col, nr, col, promoRow);

        if (row == startRow) {
            const int twoStepRow = row + 2 * dir;
            if (board.isInside(twoStepRow, col) && board.isEmpty(twoStepRow, col)) {
                moves.emplace_back(row, col, twoStepRow, col);
            }
        }
    }

    for (int dc : {-1, 1}) {
        const int nc = col + dc;
        if (!board.isInside(nr, nc)) {
            continue;
        }
        const auto target = board.getPiece(nr, nc);
        if (target && target->getColor() != pieceColor) {
            appendPawnMove(moves, row, col, nr, nc, promoRow);
        } else if (nr == board.getEnPassantRow() && nc == board.getEnPassantCol()) {
            moves.emplace_back(row, col, nr, nc);
        }
    }

    return moves;
}
