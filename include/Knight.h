#pragma once

#include "Piece.h"

class Knight : public Piece {
public:
    explicit Knight(Color color) : Piece(color) {}

    std::vector<Move> getPseudoLegalMoves(const Board& board, int row, int col) const override;
    char getSymbol() const override { return pieceColor == Color::White ? 'N' : 'n'; }
};
