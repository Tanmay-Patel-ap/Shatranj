#pragma once

#include "Piece.h"

class King : public Piece {
private:
    bool hasMoved;

public:
    explicit King(Color color) : Piece(color), hasMoved(false) {}

    bool getHasMoved() const { return hasMoved; }
    void setHasMoved(bool value) { hasMoved = value; }

    std::vector<Move> getPseudoLegalMoves(const Board& board, int row, int col) const override;
    char getSymbol() const override { return pieceColor == Color::White ? 'K' : 'k'; }
};
