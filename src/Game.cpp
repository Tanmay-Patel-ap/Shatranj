#include "Game.h"
#include "Bot.h"
#include <algorithm>
#include <cctype>

Game::Game() {
    startMatch(MatchConfig{});
}

void Game::startMatch(const MatchConfig& matchConfig) {
    config = matchConfig;
    config.botDepth = std::clamp(config.botDepth, 2, 5);
    config.hintDepth = std::clamp(config.hintDepth, 2, 4);
    config.whiteMinutes = std::max(0, config.whiteMinutes);
    config.blackMinutes = std::max(0, config.blackMinutes);
    config.incrementSeconds = std::max(0, config.incrementSeconds);
    botColor = (config.humanSide == Color::White) ? Color::Black : Color::White;
    reset();
}

void Game::reset() {
    board = Board();
    clock.init(config.whiteMinutes, config.blackMinutes, config.incrementSeconds);
    clock.start();
    currentTurn = Color::White;
    status = GameStatus::Ongoing;
    winner = Color::White;
    selectedRow = -1;
    selectedCol = -1;
    highlightedMoves.clear();
    promotionPending = false;
    pendingPromotionMove = Move();
    clearTransientPrompts();
    refreshMetrics();
}

void Game::refreshMetrics() {
    inCheck = board.isInCheck(currentTurn);
    evalCentipawns = Bot::evaluateBoard(board);
    materialAdvantage = Bot::getMaterialAdvantage(board);
}

void Game::clearSelection() {
    selectedRow = -1;
    selectedCol = -1;
    highlightedMoves.clear();
}

void Game::clearTransientPrompts() {
    hintMove = Move();
    drawOffered = false;
    drawDeclinedNotice = false;
}

void Game::commitMove(const Move& move) {
    board.makeMove(move);
    clearSelection();
    clearTransientPrompts();

    clock.switchTurn(currentTurn);
    const Color prevTurn = currentTurn;
    currentTurn = (currentTurn == Color::White) ? Color::Black : Color::White;
    refreshMetrics();

    if (board.isCheckmate(currentTurn)) {
        status = GameStatus::Checkmate;
        winner = prevTurn;
        clock.stop();
    } else if (board.isStalemate(currentTurn)) {
        status = GameStatus::Stalemate;
        clock.stop();
    } else if (board.isInsufficientMaterial()) {
        status = GameStatus::InsufficientMaterial;
        clock.stop();
    }
}

void Game::update() {
    if (status != GameStatus::Ongoing) {
        return;
    }

    clock.update(currentTurn);
    if (clock.isFlagged(currentTurn)) {
        const Color opponent = (currentTurn == Color::White) ? Color::Black : Color::White;
        if (board.hasMatingMaterial(opponent)) {
            status = GameStatus::TimeoutWin;
            winner = opponent;
        } else {
            status = GameStatus::TimeoutDraw;
        }
        clock.stop();
        clearSelection();
        clearTransientPrompts();
        promotionPending = false;
    }
}

bool Game::isBotTurn() const {
    return config.mode == GameMode::VsBot &&
           status == GameStatus::Ongoing &&
           !promotionPending &&
           currentTurn == botColor;
}

bool Game::selectSquare(int row, int col) {
    if (status != GameStatus::Ongoing || promotionPending || drawOffered || isBotTurn() || !board.isInside(row, col)) {
        return false;
    }
    drawDeclinedNotice = false;

    if (selectedRow != -1) {
        for (const auto& move : highlightedMoves) {
            if (move.toRow == row && move.toCol == col) {
                if (move.promotion != '\0') {
                    promotionPending = true;
                    pendingPromotionMove = move;
                    clearSelection();
                    return true;
                }
                commitMove(move);
                return true;
            }
        }
    }

    const auto clicked = board.getPiece(row, col);
    if (clicked && clicked->getColor() == currentTurn) {
        selectedRow = row;
        selectedCol = col;
        highlightedMoves = board.getLegalMovesFrom(row, col);
        return false;
    }

    clearSelection();
    return false;
}

bool Game::choosePromotion(char pieceChar) {
    if (!promotionPending) {
        return false;
    }
    const char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(pieceChar)));
    pendingPromotionMove.promotion = (upper == 'Q' || upper == 'R' || upper == 'B' || upper == 'N') ? upper : 'Q';
    promotionPending = false;
    commitMove(pendingPromotionMove);
    return true;
}

bool Game::playBotMove() {
    if (!isBotTurn()) {
        return false;
    }
    const Move best = Bot::getBestMove(board, botColor, config.botDepth);
    if (best.fromRow == -1) {
        return false;
    }
    commitMove(best);
    return true;
}

bool Game::requestHint() {
    if (!config.hintsEnabled || status != GameStatus::Ongoing || promotionPending || drawOffered || isBotTurn()) {
        return false;
    }
    drawDeclinedNotice = false;
    hintMove = Bot::getBestMove(board, currentTurn, config.hintDepth);
    return hintMove.fromRow != -1;
}

bool Game::resign() {
    if (status != GameStatus::Ongoing) {
        return false;
    }
    const Color resigner = (config.mode == GameMode::VsBot) ? config.humanSide : currentTurn;
    winner = (resigner == Color::White) ? Color::Black : Color::White;
    status = GameStatus::Resigned;
    promotionPending = false;
    clearSelection();
    clearTransientPrompts();
    clock.stop();
    return true;
}

bool Game::offerDraw() {
    if (status != GameStatus::Ongoing || promotionPending || drawOffered || isBotTurn()) {
        return false;
    }
    drawDeclinedNotice = false;

    if (config.mode == GameMode::VsBot) {
        const int botEval = (botColor == Color::White) ? evalCentipawns : -evalCentipawns;
        if (botEval <= 50) {
            status = GameStatus::DrawAgreed;
            clearSelection();
            clearTransientPrompts();
            clock.stop();
        } else {
            drawDeclinedNotice = true;
        }
        return true;
    }

    drawOffered = true;
    return true;
}

bool Game::respondDraw(bool accept) {
    if (!drawOffered || status != GameStatus::Ongoing) {
        return false;
    }
    drawOffered = false;
    if (accept) {
        status = GameStatus::DrawAgreed;
        clearSelection();
        clearTransientPrompts();
        clock.stop();
    }
    return true;
}

bool Game::canUndo() const {
    if (!config.undoEnabled || status == GameStatus::TimeoutWin ||
        status == GameStatus::TimeoutDraw || status == GameStatus::Resigned ||
        status == GameStatus::DrawAgreed || isBotTurn()) {
        return false;
    }
    if (promotionPending) {
        return true;
    }
    if (config.mode == GameMode::VsBot) {
        return (currentTurn == botColor) ? board.canUndo() : (board.getHistorySize() >= 2);
    }
    return board.canUndo();
}

bool Game::undoMove() {
    if (!canUndo()) {
        return false;
    }
    if (promotionPending) {
        promotionPending = false;
        pendingPromotionMove = Move();
        clearSelection();
        return true;
    }

    const int plies = (config.mode == GameMode::VsBot && currentTurn != botColor) ? 2 : 1;
    for (int i = 0; i < plies; ++i) {
        board.unmakeMove();
        currentTurn = (currentTurn == Color::White) ? Color::Black : Color::White;
    }

    clearSelection();
    clearTransientPrompts();
    status = GameStatus::Ongoing;
    refreshMetrics();
    clock.start();
    return true;
}

std::string Game::getStatusText() const {
    switch (status) {
        case GameStatus::Checkmate:
            return (winner == Color::White) ? "Checkmate! White Wins" : "Checkmate! Black Wins";
        case GameStatus::Stalemate:
            return "Stalemate! Draw";
        case GameStatus::InsufficientMaterial:
            return "Draw: Insufficient Material";
        case GameStatus::Resigned:
            return (winner == Color::White) ? "Black Resigned! White Wins" : "White Resigned! Black Wins";
        case GameStatus::DrawAgreed:
            return "Draw by Agreement";
        case GameStatus::TimeoutWin:
            return (winner == Color::White) ? "Time Out! White Wins" : "Time Out! Black Wins";
        case GameStatus::TimeoutDraw:
            return "Time Out! Draw";
        case GameStatus::Ongoing:
        default:
            if (promotionPending) return "Choose Promotion";
            if (drawOffered) return "Accept Draw Offer?";
            if (drawDeclinedNotice) return "Bot Declined Draw";
            if (isBotTurn()) return "Bot Thinking...";
            if (inCheck) return (currentTurn == Color::White) ? "White in Check!" : "Black in Check!";
            return (currentTurn == Color::White) ? "White's Turn" : "Black's Turn";
    }
}
