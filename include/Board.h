#pragma once

#include "Move.h"
#include "Piece.h"
#include <array>
#include <memory>
#include <vector>

struct UndoState {
    Move move;
    std::shared_ptr<Piece> capturedPiece;
    std::shared_ptr<Piece> promotedFromPiece;
    int capturedRow;
    int capturedCol;
    bool movedPiecePriorHasMoved;
    int priorEnPassantRow;
    int priorEnPassantCol;
    bool wasCastle;
};

class Board {
private:
    std::array<std::array<std::shared_ptr<Piece>, 8>, 8> squares;
    std::vector<UndoState> history;
    int enPassantRow;
    int enPassantCol;

public:
    Board();

    void clear();
    std::shared_ptr<Piece> getPiece(int row, int col) const;
    void setPiece(int row, int col, std::shared_ptr<Piece> piece);

    int getEnPassantRow() const { return enPassantRow; }
    int getEnPassantCol() const { return enPassantCol; }

    bool isInside(int row, int col) const;
    bool isEmpty(int row, int col) const;

    bool isSquareAttacked(int row, int col, Color attackerColor) const;
    bool isInCheck(Color color) const;

    void makeMove(const Move& move);
    void unmakeMove();
    bool canUndo() const { return !history.empty(); }
    Move getLastMove() const;

    std::vector<Move> getLegalMoves(Color color);
    std::vector<Move> getLegalMovesFrom(int row, int col);

    bool isCheckmate(Color color);
    bool isStalemate(Color color);
    bool hasMatingMaterial(Color color) const;
    bool isInsufficientMaterial() const;

    void printBoard() const;
};
