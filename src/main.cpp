#include "Game.h"
#include "Renderer.h"
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>
#include <thread>

namespace {

bool containsMove(const std::vector<Move>& moves, int fr, int fc, int tr, int tc, char promo = '\0') {
    return std::any_of(moves.begin(), moves.end(), [&](const Move& m) {
        return m.fromRow == fr && m.fromCol == fc &&
               m.toRow == tr && m.toCol == tc &&
               m.promotion == promo;
    });
}

uint64_t perft(Board& board, int depth, Color turn) {
    if (depth == 0) {
        return 1;
    }
    const Color nextTurn = (turn == Color::White) ? Color::Black : Color::White;
    uint64_t nodes = 0;
    for (const auto& move : board.getLegalMoves(turn)) {
        board.makeMove(move);
        nodes += perft(board, depth - 1, nextTurn);
        board.unmakeMove();
    }
    return nodes;
}

int runVerificationTests() {
    Board board;
    assert(perft(board, 1, Color::White) == 20);
    assert(perft(board, 2, Color::White) == 400);
    assert(perft(board, 3, Color::White) == 8902);
    std::cout << "[PASS] Perft(1)=20, Perft(2)=400, Perft(3)=8902\n";

    Game game(5, 2);
    assert(game.getCurrentTurn() == Color::White);
    assert(game.getStatus() == GameStatus::Ongoing);
    assert(!game.selectSquare(6, 4));
    assert(game.getSelectedRow() == 6 && game.getSelectedCol() == 4);
    assert(game.selectSquare(4, 4));
    assert(game.getCurrentTurn() == Color::Black);
    assert(game.getHasLastMove());

    assert(!game.selectSquare(1, 4));
    assert(game.selectSquare(3, 4));
    assert(!game.selectSquare(7, 6));
    assert(game.selectSquare(5, 5));
    assert(!game.selectSquare(0, 1));
    assert(game.selectSquare(2, 2));
    assert(!game.selectSquare(7, 5));
    assert(game.selectSquare(4, 2));
    assert(!game.selectSquare(0, 5));
    assert(game.selectSquare(3, 2));
    assert(!game.selectSquare(7, 4));
    assert(containsMove(game.getHighlightedMoves(), 7, 4, 7, 6));
    assert(game.selectSquare(7, 6));
    assert(game.getBoard().getPiece(7, 6)->getSymbol() == 'K');
    assert(game.getBoard().getPiece(7, 5)->getSymbol() == 'R');
    std::cout << "[PASS] Game click-to-move & castling\n";

    game.reset();
    game.selectSquare(6, 5); game.selectSquare(5, 5);
    game.selectSquare(1, 4); game.selectSquare(3, 4);
    game.selectSquare(6, 6); game.selectSquare(4, 6);
    game.selectSquare(0, 3); game.selectSquare(4, 7);
    assert(game.getStatus() == GameStatus::Checkmate);
    assert(game.getWinner() == Color::Black);
    assert(game.canUndo());
    assert(game.undoMove());
    assert(game.getStatus() == GameStatus::Ongoing);
    assert(game.getCurrentTurn() == Color::Black);
    assert(game.undoMove());
    assert(game.undoMove());
    assert(game.undoMove());
    assert(!game.canUndo());
    assert(!game.getHasLastMove());
    std::cout << "[PASS] Game checkmate detection & undo\n";

    game.reset();
    game.selectSquare(6, 4); game.selectSquare(4, 4);
    game.selectSquare(1, 3); game.selectSquare(3, 3);
    game.selectSquare(4, 4); game.selectSquare(3, 3);
    game.selectSquare(1, 2); game.selectSquare(2, 2);
    game.selectSquare(3, 3); game.selectSquare(2, 2);
    game.selectSquare(1, 4); game.selectSquare(2, 4);
    game.selectSquare(2, 2); game.selectSquare(1, 1);
    game.selectSquare(0, 5); game.selectSquare(3, 2);
    game.selectSquare(1, 1);
    assert(game.selectSquare(0, 0));
    assert(game.isPromotionPending());
    assert(game.undoMove());
    assert(!game.isPromotionPending());
    assert(game.getCurrentTurn() == Color::White);
    game.selectSquare(1, 1);
    assert(game.selectSquare(0, 0));
    assert(game.isPromotionPending());
    assert(game.choosePromotion('N'));
    assert(!game.isPromotionPending());
    assert(game.getBoard().getPiece(0, 0)->getSymbol() == 'N');
    std::cout << "[PASS] Game promotion UI flow\n";

    ChessClock clock;
    clock.initMs(200, 200, 100);
    clock.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(30));
    clock.update(Color::White);
    const long long beforeSwitch = clock.getRemainingMs(Color::White);
    assert(beforeSwitch < 200);
    clock.switchTurn(Color::White);
    assert(clock.getRemainingMs(Color::White) == beforeSwitch + 100);
    std::this_thread::sleep_for(std::chrono::milliseconds(250));
    clock.update(Color::Black);
    assert(clock.isFlagged(Color::Black));
    std::cout << "[PASS] ChessClock tick, increment & flagging\n";

    game.setTimeControl(1, 10, 3);
    assert(game.getClock().getFormattedTime(Color::White) == "01:00");
    assert(game.getClock().getFormattedTime(Color::Black) == "10:00");
    game.reset();
    assert(game.getClock().getFormattedTime(Color::White) == "01:00");
    assert(game.getClock().getFormattedTime(Color::Black) == "10:00");
    std::cout << "[PASS] Asymmetric custom timer (1m vs 10m + 3s)\n";

    std::cout << "\nALL v0.3 TESTS PASSED!\n";
    return 0;
}

}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--test") {
        return runVerificationTests();
    }

    Game game(5, 2);
    Renderer renderer;

    while (renderer.isOpen()) {
        renderer.processEvents(game);
        if (!renderer.isSetupOpen()) {
            game.update();
        }
        renderer.draw(game);
    }

    return 0;
}
