#pragma once

#include "Move.h"
#include "Piece.h"
#include <array>
#include <memory>
#include <vector>

struct UndoState {
    Move move;
    std::shared_ptr<Piece> capturedPiece;
    bool movedPiecePriorHasMoved;
};

class Board {
private:
    std::array<std::array<std::shared_ptr<Piece>, 8>, 8> squares;
    std::vector<UndoState> history;

public:
    Board();

    std::shared_ptr<Piece> getPiece(int row, int col) const;

    bool isInside(int row, int col) const;
    bool isEmpty(int row, int col) const;

    bool isSquareAttacked(int row, int col, Color attackerColor) const;
    bool isInCheck(Color color) const;

    void makeMove(const Move& move);
    void unmakeMove();

    std::vector<Move> getLegalMoves(Color color);
    std::vector<Move> getLegalMovesFrom(int row, int col);

    void printBoard() const;
};
