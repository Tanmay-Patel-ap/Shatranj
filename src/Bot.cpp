#include "Bot.h"
#include <array>
#include <cctype>

namespace {

using PST = std::array<std::array<int, 8>, 8>;

constexpr PST PAWN_PST = {{
    {{  0,   0,   0,   0,   0,   0,   0,   0}},
    {{ 50,  50,  50,  50,  50,  50,  50,  50}},
    {{ 10,  10,  20,  30,  30,  20,  10,  10}},
    {{  5,   5,  10,  25,  25,  10,   5,   5}},
    {{  0,   0,   0,  20,  20,   0,   0,   0}},
    {{  5,  -5, -10,   0,   0, -10,  -5,   5}},
    {{  5,  10,  10, -20, -20,  10,  10,   5}},
    {{  0,   0,   0,   0,   0,   0,   0,   0}}
}};

constexpr PST KNIGHT_PST = {{
    {{-50, -40, -30, -30, -30, -30, -40, -50}},
    {{-40, -20,   0,   0,   0,   0, -20, -40}},
    {{-30,   0,  10,  15,  15,  10,   0, -30}},
    {{-30,   5,  15,  20,  20,  15,   5, -30}},
    {{-30,   0,  15,  20,  20,  15,   0, -30}},
    {{-30,   5,  10,  15,  15,  10,   5, -30}},
    {{-40, -20,   0,   5,   5,   0, -20, -40}},
    {{-50, -40, -30, -30, -30, -30, -40, -50}}
}};

constexpr PST BISHOP_PST = {{
    {{-20, -10, -10, -10, -10, -10, -10, -20}},
    {{-10,   0,   0,   0,   0,   0,   0, -10}},
    {{-10,   0,   5,  10,  10,   5,   0, -10}},
    {{-10,   5,   5,  10,  10,   5,   5, -10}},
    {{-10,   0,  10,  10,  10,  10,   0, -10}},
    {{-10,  10,  10,  10,  10,  10,  10, -10}},
    {{-10,   5,   0,   0,   0,   0,   5, -10}},
    {{-20, -10, -10, -10, -10, -10, -10, -20}}
}};

constexpr PST ROOK_PST = {{
    {{  0,   0,   0,   0,   0,   0,   0,   0}},
    {{  5,  10,  10,  10,  10,  10,  10,   5}},
    {{ -5,   0,   0,   0,   0,   0,   0,  -5}},
    {{ -5,   0,   0,   0,   0,   0,   0,  -5}},
    {{ -5,   0,   0,   0,   0,   0,   0,  -5}},
    {{ -5,   0,   0,   0,   0,   0,   0,  -5}},
    {{ -5,   0,   0,   0,   0,   0,   0,  -5}},
    {{  0,   0,   0,   5,   5,   0,   0,   0}}
}};

constexpr PST QUEEN_PST = {{
    {{-20, -10, -10,  -5,  -5, -10, -10, -20}},
    {{-10,   0,   0,   0,   0,   0,   0, -10}},
    {{-10,   0,   5,   5,   5,   5,   0, -10}},
    {{ -5,   0,   5,   5,   5,   5,   0,  -5}},
    {{ -5,   0,   5,   5,   5,   5,   0,  -5}},
    {{-10,   0,   5,   5,   5,   5,   0, -10}},
    {{-10,   0,   0,   0,   0,   0,   0, -10}},
    {{-20, -10, -10,  -5,  -5, -10, -10, -20}}
}};

constexpr PST KING_PST = {{
    {{-30, -40, -40, -50, -50, -40, -40, -30}},
    {{-30, -40, -40, -50, -50, -40, -40, -30}},
    {{-30, -40, -40, -50, -50, -40, -40, -30}},
    {{-30, -40, -40, -50, -50, -40, -40, -30}},
    {{-20, -30, -30, -40, -40, -30, -30, -20}},
    {{-10, -20, -20, -20, -20, -20, -20, -10}},
    {{ 20,  20,   0,   0,   0,   0,  20,  20}},
    {{ 20,  30,  10,   0,   0,  10,  30,  20}}
}};

int standardMaterialPoints(char lowerSymbol) {
    switch (lowerSymbol) {
        case 'p': return 1;
        case 'n': return 3;
        case 'b': return 3;
        case 'r': return 5;
        case 'q': return 9;
        default:  return 0;
    }
}

int piecePstBonus(char lowerSymbol, int tableRow, int col) {
    switch (lowerSymbol) {
        case 'p': return PAWN_PST[tableRow][col];
        case 'n': return KNIGHT_PST[tableRow][col];
        case 'b': return BISHOP_PST[tableRow][col];
        case 'r': return ROOK_PST[tableRow][col];
        case 'q': return QUEEN_PST[tableRow][col];
        case 'k': return KING_PST[tableRow][col];
        default:  return 0;
    }
}

int pieceScore(char lowerSymbol, int tableRow, int col) {
    const int material = (lowerSymbol == 'k') ? 20000 : standardMaterialPoints(lowerSymbol) * 100;
    return material + piecePstBonus(lowerSymbol, tableRow, col);
}

int scoreBoard(const Board& board, bool includePstAndKing) {
    int score = 0;
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            const auto piece = board.getPiece(row, col);
            if (!piece) {
                continue;
            }
            const char lower = static_cast<char>(std::tolower(static_cast<unsigned char>(piece->getSymbol())));
            const bool isWhite = (piece->getColor() == Color::White);
            const int tableRow = isWhite ? row : (7 - row);
            const int value = includePstAndKing
                ? pieceScore(lower, tableRow, col)
                : standardMaterialPoints(lower);
            score += isWhite ? value : -value;
        }
    }
    return score;
}

}

int Bot::evaluateBoard(const Board& board) {
    return scoreBoard(board, true);
}

int Bot::getMaterialAdvantage(const Board& board) {
    return scoreBoard(board, false);
}
