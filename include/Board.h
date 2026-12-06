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
    int whiteKingRow;
    int whiteKingCol;
    int blackKingRow;
    int blackKingCol;

    void setKingSquare(Color color, int row, int col);
    bool hasAnyLegalMove(Color color);

public:
    Board();

    std::shared_ptr<Piece> getPiece(int row, int col) const;

    int getEnPassantRow() const { return enPassantRow; }
    int getEnPassantCol() const { return enPassantCol; }
    int getKingRow(Color color) const { return (color == Color::White) ? whiteKingRow : blackKingRow; }
    int getKingCol(Color color) const { return (color == Color::White) ? whiteKingCol : blackKingCol; }

    bool isInside(int row, int col) const;
    bool isEmpty(int row, int col) const;

    bool isSquareAttacked(int row, int col, Color attackerColor) const;
    bool isInCheck(Color color) const;

    void makeMove(const Move& move);
    void unmakeMove();
    bool canUndo() const { return !history.empty(); }
    int getHistorySize() const { return static_cast<int>(history.size()); }
    Move getLastMove() const;

    std::vector<Move> getLegalMoves(Color color);
    std::vector<Move> getLegalMovesFrom(int row, int col);

    bool isCheckmate(Color color);
    bool isStalemate(Color color);
    bool hasMatingMaterial(Color color) const;
    bool isInsufficientMaterial() const;

    void printBoard() const;
};
