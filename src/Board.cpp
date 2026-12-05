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

template <std::size_t N>
bool isAttackedByStep(const Board& board,
                      int row,
                      int col,
                      const std::array<GridOffset, N>& offsets,
                      Color attackerColor,
                      char sym) {
    for (const auto& [dr, dc] : offsets) {
        if (matchesAttacker(board.getPiece(row + dr, col + dc), attackerColor, sym)) {
            return true;
        }
    }
    return false;
}

template <std::size_t N>
bool isAttackedAlongRays(const Board& board,
                         int row,
                         int col,
                         const std::array<GridOffset, N>& directions,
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

MaterialCount countMaterial(const std::array<std::array<std::shared_ptr<Piece>, 8>, 8>& squares, Color color) {
    MaterialCount count;
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            const auto& piece = squares[r][c];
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

Board::Board()
    : enPassantRow(-1),
      enPassantCol(-1),
      whiteKingRow(7),
      whiteKingCol(4),
      blackKingRow(0),
      blackKingCol(4) {
    for (auto& row : squares) {
        row.fill(nullptr);
    }

    setupBackRank(squares[0], Color::Black);
    setupBackRank(squares[7], Color::White);

    for (int col = 0; col < 8; ++col) {
        squares[1][col] = std::make_shared<Pawn>(Color::Black);
        squares[6][col] = std::make_shared<Pawn>(Color::White);
    }
}

void Board::setKingSquare(Color color, int row, int col) {
    if (color == Color::White) {
        whiteKingRow = row;
        whiteKingCol = col;
    } else {
        blackKingRow = row;
        blackKingCol = col;
    }
}

std::shared_ptr<Piece> Board::getPiece(int row, int col) const {
    if (!isInside(row, col)) {
        return nullptr;
    }
    return squares[row][col];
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

    static constexpr std::array<GridOffset, 8> knightOffsets = {{
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
    }};
    if (isAttackedByStep(*this, row, col, knightOffsets, attackerColor, 'n')) {
        return true;
    }

    static constexpr std::array<GridOffset, 8> kingOffsets = {{
        {-1, -1}, {-1, 0}, {-1, 1},
        {0, -1},           {0, 1},
        {1, -1},  {1, 0},  {1, 1}
    }};
    if (isAttackedByStep(*this, row, col, kingOffsets, attackerColor, 'k')) {
        return true;
    }

    static constexpr std::array<GridOffset, 4> orthogonalDirs = {{
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    }};
    if (isAttackedAlongRays(*this, row, col, orthogonalDirs, attackerColor, 'r')) {
        return true;
    }

    static constexpr std::array<GridOffset, 4> diagonalDirs = {{
        {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
    }};
    return isAttackedAlongRays(*this, row, col, diagonalDirs, attackerColor, 'b');
}

bool Board::isInCheck(Color color) const {
    const int kRow = (color == Color::White) ? whiteKingRow : blackKingRow;
    const int kCol = (color == Color::White) ? whiteKingCol : blackKingCol;
    return isInside(kRow, kCol) && isSquareAttacked(kRow, kCol, enemyOf(color));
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

    const char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(movingPiece->getSymbol())));
    if (lower == 'k') {
        auto* king = static_cast<King*>(movingPiece.get());
        state.movedPiecePriorHasMoved = king->getHasMoved();
        king->setHasMoved(true);
        setKingSquare(movingPiece->getColor(), move.toRow, move.toCol);

        if (std::abs(move.toCol - move.fromCol) == 2) {
            state.wasCastle = true;
            const int rookFromCol = (move.toCol == 6) ? 7 : 0;
            const int rookToCol = (move.toCol == 6) ? 5 : 3;
            auto& rookPiece = squares[move.fromRow][rookFromCol];
            if (rookPiece && std::tolower(static_cast<unsigned char>(rookPiece->getSymbol())) == 'r') {
                static_cast<Rook*>(rookPiece.get())->setHasMoved(true);
            }
            squares[move.fromRow][rookToCol] = std::move(rookPiece);
            rookPiece = nullptr;
        }
    } else if (lower == 'r') {
        auto* rook = static_cast<Rook*>(movingPiece.get());
        state.movedPiecePriorHasMoved = rook->getHasMoved();
        rook->setHasMoved(true);
    } else if (lower == 'p') {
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

    if (lower == 'p' && (move.toRow == 0 || move.toRow == 7)) {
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

    const char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(movedPiece->getSymbol())));
    if (lower == 'k') {
        auto* king = static_cast<King*>(movedPiece.get());
        king->setHasMoved(state.movedPiecePriorHasMoved);
        setKingSquare(movedPiece->getColor(), state.move.fromRow, state.move.fromCol);

        if (state.wasCastle) {
            const int rookFromCol = (state.move.toCol == 6) ? 7 : 0;
            const int rookToCol = (state.move.toCol == 6) ? 5 : 3;
            auto& rookSlot = squares[state.move.fromRow][rookToCol];
            if (rookSlot && std::tolower(static_cast<unsigned char>(rookSlot->getSymbol())) == 'r') {
                static_cast<Rook*>(rookSlot.get())->setHasMoved(false);
            }
            squares[state.move.fromRow][rookFromCol] = std::move(rookSlot);
            rookSlot = nullptr;
        }
    } else if (lower == 'r') {
        static_cast<Rook*>(movedPiece.get())->setHasMoved(state.movedPiecePriorHasMoved);
    }
}

bool Board::hasAnyLegalMove(Color color) {
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            const auto& piece = squares[r][c];
            if (!piece || piece->getColor() != color) {
                continue;
            }
            for (const auto& move : piece->getPseudoLegalMoves(*this, r, c)) {
                makeMove(move);
                const bool safe = !isInCheck(color);
                unmakeMove();
                if (safe) {
                    return true;
                }
            }
        }
    }
    return false;
}

std::vector<Move> Board::getLegalMoves(Color color) {
    std::vector<Move> legalMoves;
    legalMoves.reserve(40);
    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            const auto& piece = squares[r][c];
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
    const auto pseudo = piece->getPseudoLegalMoves(*this, row, col);
    legalMoves.reserve(pseudo.size());
    for (const auto& move : pseudo) {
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
    return isInCheck(color) && !hasAnyLegalMove(color);
}

bool Board::isStalemate(Color color) {
    return !isInCheck(color) && !hasAnyLegalMove(color);
}

bool Board::hasMatingMaterial(Color color) const {
    const MaterialCount count = countMaterial(squares, color);
    return count.pawnsOrMajors > 0 || count.minors >= 2;
}

bool Board::isInsufficientMaterial() const {
    const MaterialCount white = countMaterial(squares, Color::White);
    const MaterialCount black = countMaterial(squares, Color::Black);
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
