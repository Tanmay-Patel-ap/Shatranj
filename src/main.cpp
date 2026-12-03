#include "Board.h"
#include <iostream>

namespace {

int countPseudoLegalMoves(const Board& board, Color side) {
    int total = 0;
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            const auto piece = board.getPiece(r, c);
            if (piece && piece->getColor() == side) {
                total += static_cast<int>(piece->getPseudoLegalMoves(board, r, c).size());
            }
        }
    }
    return total;
}

}

int main() {
    Board board;
    std::cout << "=== Shatranj (v0.1): Initial Board ===\n";
    board.printBoard();

    std::cout << "\nInitial pseudo-legal moves -> White: "
              << countPseudoLegalMoves(board, Color::White)
              << ", Black: "
              << countPseudoLegalMoves(board, Color::Black) << '\n';

    const auto g1Knight = board.getPiece(7, 6);
    if (g1Knight) {
        std::cout << "White Knight at g1 pseudo-legal targets:";
        for (const auto& move : g1Knight->getPseudoLegalMoves(board, 7, 6)) {
            std::cout << ' ' << static_cast<char>('a' + move.toCol)
                      << static_cast<char>('8' - move.toRow);
        }
        std::cout << '\n';
    }

    return 0;
}
