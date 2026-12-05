#include "Game.h"
#include "Bot.h"
#include <cctype>

Game::Game(int baseMinutes, int incSeconds) {
    setTimeControl(baseMinutes, baseMinutes, incSeconds);
}

void Game::setTimeControl(int wMinutes, int bMinutes, int incSeconds) {
    whiteMinutes = (wMinutes > 0) ? wMinutes : 1;
    blackMinutes = (bMinutes > 0) ? bMinutes : 1;
    incrementSeconds = (incSeconds >= 0) ? incSeconds : 0;
    reset();
}

void Game::reset() {
    board = Board();
    clock.init(whiteMinutes, blackMinutes, incrementSeconds);
    clock.start();
    currentTurn = Color::White;
    status = GameStatus::Ongoing;
    winner = Color::White;
    selectedRow = -1;
    selectedCol = -1;
    highlightedMoves.clear();
    promotionPending = false;
    pendingPromotionMove = Move();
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

void Game::commitMove(const Move& move) {
    board.makeMove(move);
    clearSelection();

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
        promotionPending = false;
    }
}

bool Game::selectSquare(int row, int col) {
    if (status != GameStatus::Ongoing || promotionPending || !board.isInside(row, col)) {
        return false;
    }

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
    if (upper != 'Q' && upper != 'R' && upper != 'B' && upper != 'N') {
        pendingPromotionMove.promotion = 'Q';
    } else {
        pendingPromotionMove.promotion = upper;
    }
    promotionPending = false;
    commitMove(pendingPromotionMove);
    return true;
}

bool Game::canUndo() const {
    if (status == GameStatus::TimeoutWin || status == GameStatus::TimeoutDraw) {
        return false;
    }
    return promotionPending || board.canUndo();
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

    board.unmakeMove();
    clearSelection();
    currentTurn = (currentTurn == Color::White) ? Color::Black : Color::White;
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
        case GameStatus::TimeoutWin:
            return (winner == Color::White) ? "Time Out! White Wins" : "Time Out! Black Wins";
        case GameStatus::TimeoutDraw:
            return "Time Out! Draw";
        case GameStatus::Ongoing:
        default:
            if (promotionPending) {
                return "Choose Promotion";
            }
            if (inCheck) {
                return (currentTurn == Color::White) ? "White in Check!" : "Black in Check!";
            }
            return (currentTurn == Color::White) ? "White's Turn" : "Black's Turn";
    }
}
