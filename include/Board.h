#pragma once

#include "Piece.h"
#include <array>
#include <memory>

class Board {
private:
    std::array<std::array<std::shared_ptr<Piece>, 8>, 8> squares;

public:
    Board();

    std::shared_ptr<Piece> getPiece(int row, int col) const;
    bool isInside(int row, int col) const;
    bool isEmpty(int row, int col) const;
    void printBoard() const;
};
