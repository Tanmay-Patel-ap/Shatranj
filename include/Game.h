#pragma once

#include "Board.h"
#include "ChessClock.h"
#include "Move.h"
#include "Piece.h"
#include <string>
#include <vector>

enum class GameStatus {
    Ongoing,
    Checkmate,
    Stalemate,
    InsufficientMaterial,
    TimeoutWin,
    TimeoutDraw
};

class Game {
private:
    Board board;
    ChessClock clock;
    int whiteMinutes;
    int blackMinutes;
    int incrementSeconds;
    Color currentTurn;
    GameStatus status;
    Color winner;
    int selectedRow;
    int selectedCol;
    std::vector<Move> highlightedMoves;
    bool promotionPending;
    Move pendingPromotionMove;
    bool inCheck;
    int evalCentipawns;
    int materialAdvantage;

    void clearSelection();
    void refreshMetrics();
    void commitMove(const Move& move);

public:
    Game(int baseMinutes = 5, int incSeconds = 2);

    void setTimeControl(int wMinutes, int bMinutes, int incSeconds);
    void reset();
    void update();

    bool selectSquare(int row, int col);
    bool choosePromotion(char pieceChar);
    bool undoMove();
    bool canUndo() const;

    const Board& getBoard() const { return board; }
    const ChessClock& getClock() const { return clock; }
    Color getCurrentTurn() const { return currentTurn; }
    GameStatus getStatus() const { return status; }
    Color getWinner() const { return winner; }
    int getSelectedRow() const { return selectedRow; }
    int getSelectedCol() const { return selectedCol; }
    const std::vector<Move>& getHighlightedMoves() const { return highlightedMoves; }
    bool getHasLastMove() const { return board.canUndo(); }
    Move getLastMove() const { return board.getLastMove(); }
    bool isPromotionPending() const { return promotionPending; }
    bool isCurrentSideInCheck() const { return inCheck; }
    int getEvalCentipawns() const { return evalCentipawns; }
    int getMaterialAdvantage() const { return materialAdvantage; }
    std::string getStatusText() const;
};
