#include "Bot.h"
#include <algorithm>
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

int Bot::minimaxAlphaBeta(Board& board, int depth, int alpha, int beta, bool isMaximizing) {
    if (depth == 0) {
        return evaluateBoard(board);
    }
    if (board.isInsufficientMaterial()) {
        return 0;
    }

    const Color currentSide = isMaximizing ? Color::White : Color::Black;
    const auto legalMoves = board.getLegalMoves(currentSide);

    if (legalMoves.empty()) {
        if (board.isInCheck(currentSide)) {
            return isMaximizing ? (-INFINITY_SCORE + (100 - depth))
                                : (INFINITY_SCORE - (100 - depth));
        }
        return 0;
    }

    if (isMaximizing) {
        int maxEval = -INFINITY_SCORE;
        for (const auto& move : legalMoves) {
            board.makeMove(move);
            const int eval = minimaxAlphaBeta(board, depth - 1, alpha, beta, false);
            board.unmakeMove();
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) {
                break;
            }
        }
        return maxEval;
    }

    int minEval = INFINITY_SCORE;
    for (const auto& move : legalMoves) {
        board.makeMove(move);
        const int eval = minimaxAlphaBeta(board, depth - 1, alpha, beta, true);
        board.unmakeMove();
        minEval = std::min(minEval, eval);
        beta = std::min(beta, eval);
        if (beta <= alpha) {
            break;
        }
    }
    return minEval;
}

Move Bot::getBestMove(Board& board, Color botColor, int depth) {
    const int searchDepth = std::max(1, depth);
    const auto legalMoves = board.getLegalMoves(botColor);
    if (legalMoves.empty()) {
        return Move();
    }

    const bool isMaximizing = (botColor == Color::White);
    int alpha = -INFINITY_SCORE;
    int beta = INFINITY_SCORE;
    int bestEval = isMaximizing ? -INFINITY_SCORE : INFINITY_SCORE;
    Move bestMove = legalMoves.front();

    for (const auto& move : legalMoves) {
        board.makeMove(move);
        const int eval = minimaxAlphaBeta(board, searchDepth - 1, alpha, beta, !isMaximizing);
        board.unmakeMove();

        if (isMaximizing) {
            if (eval > bestEval) {
                bestEval = eval;
                bestMove = move;
            }
            alpha = std::max(alpha, eval);
        } else {
            if (eval < bestEval) {
                bestEval = eval;
                bestMove = move;
            }
            beta = std::min(beta, eval);
        }
    }

    return bestMove;
}
