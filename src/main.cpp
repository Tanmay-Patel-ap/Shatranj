#include "Board.h"
#include <cassert>
#include <cstdint>
#include <iostream>

namespace {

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

}

int main() {
    Board board;
    std::cout << "=== Shatranj (v0.2) Verification ===\n";
    board.printBoard();

    assert(!board.isInCheck(Color::White) && !board.isInCheck(Color::Black));
    assert(perft(board, 1, Color::White) == 20);
    assert(perft(board, 2, Color::White) == 400);
    assert(perft(board, 3, Color::White) == 8902);
    std::cout << "\n[PASS] Perft(1)=20, Perft(2)=400, Perft(3)=8902\n";

    board.makeMove(Move(6, 4, 4, 4));
    board.makeMove(Move(1, 3, 2, 3));
    board.makeMove(Move(6, 3, 4, 3));
    board.makeMove(Move(0, 1, 2, 2));
    board.makeMove(Move(7, 5, 3, 1));
    assert(!board.isInCheck(Color::Black));
    assert(board.getLegalMovesFrom(2, 2).empty());
    for (int i = 0; i < 5; ++i) {
        board.unmakeMove();
    }
    std::cout << "[PASS] Pinned Knight (Bb5 pinning Nc6) & unmakeMove\n";

    board.makeMove(Move(6, 5, 5, 5));
    board.makeMove(Move(1, 4, 3, 4));
    board.makeMove(Move(6, 6, 4, 6));
    board.makeMove(Move(0, 3, 4, 7));
    assert(board.isInCheck(Color::White));
    assert(board.getLegalMoves(Color::White).empty());
    for (int i = 0; i < 4; ++i) {
        board.unmakeMove();
    }
    assert(!board.isInCheck(Color::White));
    assert(board.getLegalMoves(Color::White).size() == 20);
    std::cout << "[PASS] Fool's Mate checkmate & full state restoration\n";

    return 0;
}
