#include "Board.h"
#include "Bishop.h"
#include "King.h"
#include "Knight.h"
#include "Pawn.h"
#include "Queen.h"
#include "Rook.h"
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <utility>

namespace {

void setupBackRank(std::array<std::shared_ptr<Piece>, 8>& rank, Color color) {
    rank[0] = std::make_shared<Rook>(color);
    rank[1] = std::make_shared<Knight>(color);
    rank[2] = std::make_shared<Bishop>(color);
    rank[3] = std::make_shared<Queen>(color);
    rank[4] = std::make_shared<King>(color);
    rank[5] = std::make_shared<Bishop>(color);
    rank[6] = std::make_shared<Knight>(color);
    rank[7] = std::make_shared<Rook>(color);
}

Color enemyOf(Color color) {
    return (color == Color::White) ? Color::Black : Color::White;
}

bool matchesAttacker(const std::shared_ptr<Piece>& piece,
                     Color attackerColor,
                     char symA,
                     char symB = '\0') {
    if (!piece || piece->getColor() != attackerColor) {
        return false;
    }
    const char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(piece->getSymbol())));
    return lower == symA || (symB != '\0' && lower == symB);
}

bool isAttackedByStep(const Board& board,
                      int row,
                      int col,
                      const std::vector<std::pair<int, int>>& offsets,
                      Color attackerColor,
                      char sym) {
    for (const auto& [dr, dc] : offsets) {
        const auto target = board.getPiece(row + dr, col + dc);
        if (matchesAttacker(target, attackerColor, sym)) {
            return true;
        }
    }
    return false;
}

bool isAttackedAlongRays(const Board& board,
                         int row,
                         int col,
                         const std::vector<std::pair<int, int>>& directions,
                         Color attackerColor,
                         char sliderSym) {
    for (const auto& [dr, dc] : directions) {
        int nr = row + dr;
        int nc = col + dc;
        while (board.isInside(nr, nc)) {
            const auto target = board.getPiece(nr, nc);
            if (target) {
                if (matchesAttacker(target, attackerColor, sliderSym, 'q')) {
                    return true;
                }
                break;
            }
            nr += dr;
            nc += dc;
        }
    }
    return false;
}

std::shared_ptr<Piece> createPromotedPiece(Color color, char choice) {
    const char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(choice)));
    switch (upper) {
        case 'R': return std::make_shared<Rook>(color);
        case 'B': return std::make_shared<Bishop>(color);
        case 'N': return std::make_shared<Knight>(color);
        default:  return std::make_shared<Queen>(color);
    }
}

struct MaterialCount {
    int pawnsOrMajors = 0;
    int minors = 0;
};

MaterialCount countMaterial(const Board& board, Color color) {
    MaterialCount count;
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            const auto piece = board.getPiece(r, c);
            if (!piece || piece->getColor() != color) {
                continue;
            }
            const char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(piece->getSymbol())));
            if (lower == 'p' || lower == 'r' || lower == 'q') {
                ++count.pawnsOrMajors;
            } else if (lower == 'b' || lower == 'n') {
                ++count.minors;
            }
        }
    }
    return count;
}

}

Board::Board() : enPassantRow(-1), enPassantCol(-1) {
    clear();

    setupBackRank(squares[0], Color::Black);
    setupBackRank(squares[7], Color::White);

    for (int col = 0; col < 8; ++col) {
        squares[1][col] = std::make_shared<Pawn>(Color::Black);
        squares[6][col] = std::make_shared<Pawn>(Color::White);
    }
}

void Board::clear() {
    for (auto& row : squares) {
        row.fill(nullptr);
    }
    history.clear();
    enPassantRow = -1;
    enPassantCol = -1;
}

std::shared_ptr<Piece> Board::getPiece(int row, int col) const {
    if (!isInside(row, col)) {
        return nullptr;
    }
    return squares[row][col];
}

void Board::setPiece(int row, int col, std::shared_ptr<Piece> piece) {
    if (!isInside(row, col)) {
        return;
    }
    squares[row][col] = std::move(piece);
}

bool Board::isInside(int row, int col) const {
    return row >= 0 && row < 8 && col >= 0 && col < 8;
}

bool Board::isEmpty(int row, int col) const {
    return isInside(row, col) && squares[row][col] == nullptr;
}

bool Board::isSquareAttacked(int row, int col, Color attackerColor) const {
    const int pawnSourceRow = (attackerColor == Color::White) ? row + 1 : row - 1;
    for (int dc : {-1, 1}) {
        if (matchesAttacker(getPiece(pawnSourceRow, col + dc), attackerColor, 'p')) {
            return true;
        }
    }

    static const std::vector<std::pair<int, int>> knightOffsets = {
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
    };
    if (isAttackedByStep(*this, row, col, knightOffsets, attackerColor, 'n')) {
        return true;
    }

    static const std::vector<std::pair<int, int>> kingOffsets = {
        {-1, -1}, {-1, 0}, {-1, 1},
        {0, -1},           {0, 1},
        {1, -1},  {1, 0},  {1, 1}
    };
    if (isAttackedByStep(*this, row, col, kingOffsets, attackerColor, 'k')) {
        return true;
    }

    static const std::vector<std::pair<int, int>> orthogonalDirs = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };
    if (isAttackedAlongRays(*this, row, col, orthogonalDirs, attackerColor, 'r')) {
        return true;
    }

    static const std::vector<std::pair<int, int>> diagonalDirs = {
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    };
    return isAttackedAlongRays(*this, row, col, diagonalDirs, attackerColor, 'b');
}

bool Board::isInCheck(Color color) const {
    const char kingSym = (color == Color::White) ? 'K' : 'k';
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (squares[r][c] && squares[r][c]->getSymbol() == kingSym) {
                return isSquareAttacked(r, c, enemyOf(color));
            }
        }
    }
    return false;
}

void Board::makeMove(const Move& move) {
    if (!isInside(move.fromRow, move.fromCol) || !isInside(move.toRow, move.toCol)) {
        return;
    }
    auto movingPiece = squares[move.fromRow][move.fromCol];
    if (!movingPiece) {
        return;
    }

    UndoState state;
    state.move = move;
    state.capturedPiece = squares[move.toRow][move.toCol];
    state.capturedRow = move.toRow;
    state.capturedCol = move.toCol;
    state.promotedFromPiece = nullptr;
    state.movedPiecePriorHasMoved = false;
    state.priorEnPassantRow = enPassantRow;
    state.priorEnPassantCol = enPassantCol;
    state.wasCastle = false;

    enPassantRow = -1;
    enPassantCol = -1;

    if (auto* king = dynamic_cast<King*>(movingPiece.get())) {
        state.movedPiecePriorHasMoved = king->getHasMoved();
        king->setHasMoved(true);

        if (std::abs(move.toCol - move.fromCol) == 2) {
            state.wasCastle = true;
            const int rookFromCol = (move.toCol == 6) ? 7 : 0;
            const int rookToCol = (move.toCol == 6) ? 5 : 3;
            auto rookPiece = squares[move.fromRow][rookFromCol];
            if (auto* rook = dynamic_cast<Rook*>(rookPiece.get())) {
                rook->setHasMoved(true);
            }
            squares[move.fromRow][rookToCol] = std::move(squares[move.fromRow][rookFromCol]);
            squares[move.fromRow][rookFromCol] = nullptr;
        }
    } else if (auto* rook = dynamic_cast<Rook*>(movingPiece.get())) {
        state.movedPiecePriorHasMoved = rook->getHasMoved();
        rook->setHasMoved(true);
    } else if (dynamic_cast<Pawn*>(movingPiece.get())) {
        if (std::abs(move.toRow - move.fromRow) == 2) {
            enPassantRow = (move.fromRow + move.toRow) / 2;
            enPassantCol = move.fromCol;
        } else if (move.fromCol != move.toCol && state.capturedPiece == nullptr) {
            state.capturedRow = move.fromRow;
            state.capturedCol = move.toCol;
            state.capturedPiece = squares[state.capturedRow][state.capturedCol];
            squares[state.capturedRow][state.capturedCol] = nullptr;
        }
    }

    squares[move.toRow][move.toCol] = std::move(squares[move.fromRow][move.fromCol]);
    squares[move.fromRow][move.fromCol] = nullptr;

    if (dynamic_cast<Pawn*>(movingPiece.get()) && (move.toRow == 0 || move.toRow == 7)) {
        state.promotedFromPiece = movingPiece;
        squares[move.toRow][move.toCol] = createPromotedPiece(movingPiece->getColor(), move.promotion);
    }

    history.push_back(std::move(state));
}

Move Board::getLastMove() const {
    return history.empty() ? Move() : history.back().move;
}

void Board::unmakeMove() {
    if (history.empty()) {
        return;
    }

    const UndoState state = std::move(history.back());
    history.pop_back();

    enPassantRow = state.priorEnPassantRow;
    enPassantCol = state.priorEnPassantCol;

    auto movedPiece = state.promotedFromPiece
        ? state.promotedFromPiece
        : std::move(squares[state.move.toRow][state.move.toCol]);

    squares[state.move.fromRow][state.move.fromCol] = movedPiece;
    squares[state.move.toRow][state.move.toCol] = nullptr;

    if (state.capturedPiece) {
        squares[state.capturedRow][state.capturedCol] = state.capturedPiece;
    }

    if (auto* king = dynamic_cast<King*>(movedPiece.get())) {
        king->setHasMoved(state.movedPiecePriorHasMoved);
        if (state.wasCastle) {
            const int rookFromCol = (state.move.toCol == 6) ? 7 : 0;
            const int rookToCol = (state.move.toCol == 6) ? 5 : 3;
            auto rookPiece = std::move(squares[state.move.fromRow][rookToCol]);
            if (auto* rook = dynamic_cast<Rook*>(rookPiece.get())) {
                rook->setHasMoved(false);
            }
            squares[state.move.fromRow][rookFromCol] = std::move(rookPiece);
            squares[state.move.fromRow][rookToCol] = nullptr;
        }
    } else if (auto* rook = dynamic_cast<Rook*>(movedPiece.get())) {
        rook->setHasMoved(state.movedPiecePriorHasMoved);
    }
}

std::vector<Move> Board::getLegalMoves(Color color) {
    std::vector<Move> legalMoves;
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            const auto piece = squares[r][c];
            if (!piece || piece->getColor() != color) {
                continue;
            }
            for (const auto& move : getLegalMovesFrom(r, c)) {
                legalMoves.push_back(move);
            }
        }
    }
    return legalMoves;
}

std::vector<Move> Board::getLegalMovesFrom(int row, int col) {
    std::vector<Move> legalMoves;
    const auto piece = getPiece(row, col);
    if (!piece) {
        return legalMoves;
    }

    const Color color = piece->getColor();
    for (const auto& move : piece->getPseudoLegalMoves(*this, row, col)) {
        makeMove(move);
        const bool safe = !isInCheck(color);
        unmakeMove();
        if (safe) {
            legalMoves.push_back(move);
        }
    }
    return legalMoves;
}

bool Board::isCheckmate(Color color) {
    return isInCheck(color) && getLegalMoves(color).empty();
}

bool Board::isStalemate(Color color) {
    return !isInCheck(color) && getLegalMoves(color).empty();
}

bool Board::hasMatingMaterial(Color color) const {
    const MaterialCount count = countMaterial(*this, color);
    return count.pawnsOrMajors > 0 || count.minors >= 2;
}

bool Board::isInsufficientMaterial() const {
    const MaterialCount white = countMaterial(*this, Color::White);
    const MaterialCount black = countMaterial(*this, Color::Black);
    return white.pawnsOrMajors == 0 &&
           black.pawnsOrMajors == 0 &&
           (white.minors + black.minors) <= 1;
}

void Board::printBoard() const {
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            if (squares[row][col]) {
                std::cout << squares[row][col]->getSymbol() << ' ';
            } else {
                std::cout << ". ";
            }
        }
        std::cout << '\n';
    }
}
