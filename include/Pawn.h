#pragma once

#include "Piece.h"

class Pawn : public Piece {
public:
    explicit Pawn(Color color) : Piece(color) {}

    std::vector<Move> getPseudoLegalMoves(const Board& board, int row, int col) const override;
    char getSymbol() const override { return pieceColor == Color::White ? 'P' : 'p'; }
};
