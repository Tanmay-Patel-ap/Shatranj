#pragma once

#include "Move.h"
#include <cstddef>
#include <vector>

class Board;

enum class Color { White, Black };

struct GridOffset {
    int dr;
    int dc;
};

class Piece {
protected:
    Color pieceColor;

    void addStepMoves(const Board& board, int row, int col, const GridOffset* offsets, std::size_t count, std::vector<Move>& moves) const;
    void addSlidingMoves(const Board& board, int row, int col, const GridOffset* directions, std::size_t count, std::vector<Move>& moves) const;

public:
    explicit Piece(Color color) : pieceColor(color) {}
    virtual ~Piece() = default;

    Color getColor() const { return pieceColor; }

    virtual std::vector<Move> getPseudoLegalMoves(const Board& board, int row, int col) const = 0;
    virtual char getSymbol() const = 0;
};
