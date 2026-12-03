#pragma once

#include "Piece.h"

class Bishop : public Piece {
public:
    explicit Bishop(Color color) : Piece(color) {}

    std::vector<Move> getPseudoLegalMoves(const Board& board, int row, int col) const override;
    char getSymbol() const override { return pieceColor == Color::White ? 'B' : 'b'; }
};
