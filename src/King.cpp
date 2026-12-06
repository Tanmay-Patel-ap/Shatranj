#include "King.h"
#include "Board.h"
#include "Rook.h"
#include <iterator>

std::vector<Move> King::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static constexpr GridOffset offsets[] = {
        {-1, -1}, {-1, 0}, {-1, 1},
        {0, -1},           {0, 1},
        {1, -1},  {1, 0},  {1, 1}
    };

    std::vector<Move> moves;
    moves.reserve(10);
    addStepMoves(board, row, col, offsets, std::size(offsets), moves);

    const int homeRow = (pieceColor == Color::White) ? 7 : 0;
    if (!hasMoved && row == homeRow && col == 4) {
        const Color enemy = (pieceColor == Color::White) ? Color::Black : Color::White;
        if (!board.isSquareAttacked(homeRow, 4, enemy)) {
            const auto ksPiece = board.getPiece(homeRow, 7);
            if (ksPiece && ksPiece->getColor() == pieceColor &&
                (ksPiece->getSymbol() == 'R' || ksPiece->getSymbol() == 'r') &&
                !static_cast<const Rook*>(ksPiece.get())->getHasMoved() &&
                board.isEmpty(homeRow, 5) && board.isEmpty(homeRow, 6) &&
                !board.isSquareAttacked(homeRow, 5, enemy) &&
                !board.isSquareAttacked(homeRow, 6, enemy)) {
                moves.emplace_back(homeRow, 4, homeRow, 6);
            }

            const auto qsPiece = board.getPiece(homeRow, 0);
            if (qsPiece && qsPiece->getColor() == pieceColor &&
                (qsPiece->getSymbol() == 'R' || qsPiece->getSymbol() == 'r') &&
                !static_cast<const Rook*>(qsPiece.get())->getHasMoved() &&
                board.isEmpty(homeRow, 1) && board.isEmpty(homeRow, 2) && board.isEmpty(homeRow, 3) &&
                !board.isSquareAttacked(homeRow, 3, enemy) &&
                !board.isSquareAttacked(homeRow, 2, enemy)) {
                moves.emplace_back(homeRow, 4, homeRow, 2);
            }
        }
    }

    return moves;
}
