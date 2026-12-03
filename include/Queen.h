#pragma once

#include "Piece.h"

class Queen : public Piece {
public:
    explicit Queen(Color color) : Piece(color) {}

    std::vector<Move> getPseudoLegalMoves(const Board& board, int row, int col) const override;
    char getSymbol() const override { return pieceColor == Color::White ? 'Q' : 'q'; }
};
