#pragma once

#include "Board.h"
#include "ChessClock.h"
#include "Move.h"
#include "Piece.h"
#include <string>
#include <vector>

enum class GameMode {
    TwoPlayer,
    VsBot
};

enum class GameStatus {
    Ongoing,
    Checkmate,
    Stalemate,
    InsufficientMaterial,
    Resigned,
    DrawAgreed,
    TimeoutWin,
    TimeoutDraw
};

struct MatchConfig {
    GameMode mode = GameMode::TwoPlayer;
    Color humanSide = Color::White;
    int botDepth = 3;
    int whiteMinutes = 5;
    int blackMinutes = 5;
    int incrementSeconds = 2;
    bool undoEnabled = true;
    bool hintsEnabled = true;
    int hintDepth = 3;
};

class Game {
private:
    Board board;
    ChessClock clock;
    MatchConfig config;
    Color botColor;
    Color currentTurn;
    GameStatus status;
    Color winner;
    int selectedRow;
    int selectedCol;
    std::vector<Move> highlightedMoves;
    bool promotionPending;
    Move pendingPromotionMove;
    Move hintMove;
    bool drawOffered;
    bool drawDeclinedNotice;
    bool inCheck;
    int evalCentipawns;
    int materialAdvantage;

    void clearSelection();
    void clearTransientPrompts();
    void refreshMetrics();
    void commitMove(const Move& move);

public:
    Game();

    void startMatch(const MatchConfig& matchConfig);
    void reset();
    void update();

    bool selectSquare(int row, int col);
    bool choosePromotion(char pieceChar);
    bool playBotMove();
    bool requestHint();
    bool resign();
    bool offerDraw();
    bool respondDraw(bool accept);
    bool undoMove();
    bool canUndo() const;

    const Board& getBoard() const { return board; }
    const ChessClock& getClock() const { return clock; }
    const MatchConfig& getConfig() const { return config; }
    Color getBotColor() const { return botColor; }
    bool isBotTurn() const;
    Color getCurrentTurn() const { return currentTurn; }
    GameStatus getStatus() const { return status; }
    Color getWinner() const { return winner; }
    int getSelectedRow() const { return selectedRow; }
    int getSelectedCol() const { return selectedCol; }
    const std::vector<Move>& getHighlightedMoves() const { return highlightedMoves; }
    bool getHasLastMove() const { return board.canUndo(); }
    Move getLastMove() const { return board.getLastMove(); }
    bool getHasHint() const { return hintMove.fromRow != -1; }
    Move getHintMove() const { return hintMove; }
    bool isDrawOffered() const { return drawOffered; }
    bool isPromotionPending() const { return promotionPending; }
    bool isCurrentSideInCheck() const { return inCheck; }
    int getEvalCentipawns() const { return evalCentipawns; }
    int getMaterialAdvantage() const { return materialAdvantage; }
    std::string getStatusText() const;
};
