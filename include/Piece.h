#pragma once

#include "Move.h"
#include <utility>
#include <vector>

class Board;

enum class Color { White, Black };

class Piece {
protected:
    Color pieceColor;

    void addStepMoves(const Board& board,
                      int row,
                      int col,
                      const std::vector<std::pair<int, int>>& offsets,
                      std::vector<Move>& moves) const;

    void addSlidingMoves(const Board& board,
                         int row,
                         int col,
                         const std::vector<std::pair<int, int>>& directions,
                         std::vector<Move>& moves) const;

public:
    explicit Piece(Color color) : pieceColor(color) {}
    virtual ~Piece() = default;

    Color getColor() const { return pieceColor; }

    virtual std::vector<Move> getPseudoLegalMoves(const Board& board, int row, int col) const = 0;
    virtual char getSymbol() const = 0;
};
