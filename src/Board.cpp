#include "Board.h"
#include "Bishop.h"
#include "King.h"
#include "Knight.h"
#include "Pawn.h"
#include "Queen.h"
#include "Rook.h"
#include <iostream>

namespace {

void setupBackRank(std::array<std::shared_ptr<Piece>, 8>& rank, Color color) {
    rank[0] = std::make_shared<Rook>(color);
    rank[1] = std::make_shared<Knight>(color);
    rank[2] = std::make_shared<Bishop>(color);
    rank[3] = std::make_shared<Queen>(color);
    rank[4] = std::make_shared<King>(color);
    rank[5] = std::make_shared<Bishop>(color);
    rank[6] = std::make_shared<Knight>(color);
    rank[7] = std::make_shared<Rook>(color);
}

}

Board::Board() {
    for (auto& row : squares) {
        row.fill(nullptr);
    }

    setupBackRank(squares[0], Color::Black);
    setupBackRank(squares[7], Color::White);

    for (int col = 0; col < 8; ++col) {
        squares[1][col] = std::make_shared<Pawn>(Color::Black);
        squares[6][col] = std::make_shared<Pawn>(Color::White);
    }
}

std::shared_ptr<Piece> Board::getPiece(int row, int col) const {
    if (!isInside(row, col)) {
        return nullptr;
    }
    return squares[row][col];
}

bool Board::isInside(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

bool Board::isEmpty(int row, int col) const {
    return isInside(row, col) && squares[row][col] == nullptr;
}

void Board::printBoard() const {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            if (squares[row][col]) {
                std::cout << squares[row][col]->getSymbol() << ' ';
            } else {
                std::cout << ". ";
            }
        }
        std::cout << '\n';
    }
}
