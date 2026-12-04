#include "King.h"
#include "Board.h"
#include "Rook.h"

std::vector<Move> King::getPseudoLegalMoves(const Board& board, int row, int col) const {
    static const std::vector<std::pair<int, int>> offsets = {
        {-1, -1}, {-1, 0}, {-1, 1},
        {0, -1},           {0, 1},
        {1, -1},  {1, 0},  {1, 1}
    };

    std::vector<Move> moves;
    moves.reserve(10);
    addStepMoves(board, row, col, offsets, moves);

    const int homeRow = (pieceColor == Color::White) ? 7 : 0;
    if (!hasMoved && row == homeRow && col == 4) {
        const Color enemy = (pieceColor == Color::White) ? Color::Black : Color::White;
        if (!board.isSquareAttacked(homeRow, 4, enemy)) {
            const auto ksRook = std::dynamic_pointer_cast<Rook>(board.getPiece(homeRow, 7));
            if (ksRook && ksRook->getColor() == pieceColor && !ksRook->getHasMoved() &&
                board.isEmpty(homeRow, 5) && board.isEmpty(homeRow, 6) &&
                !board.isSquareAttacked(homeRow, 5, enemy) &&
                !board.isSquareAttacked(homeRow, 6, enemy)) {
                moves.emplace_back(homeRow, 4, homeRow, 6);
            }

            const auto qsRook = std::dynamic_pointer_cast<Rook>(board.getPiece(homeRow, 0));
            if (qsRook && qsRook->getColor() == pieceColor && !qsRook->getHasMoved() &&
                board.isEmpty(homeRow, 1) && board.isEmpty(homeRow, 2) && board.isEmpty(homeRow, 3) &&
                !board.isSquareAttacked(homeRow, 3, enemy) &&
                !board.isSquareAttacked(homeRow, 2, enemy)) {
                moves.emplace_back(homeRow, 4, homeRow, 2);
            }
        }
    }

    return moves;
}
