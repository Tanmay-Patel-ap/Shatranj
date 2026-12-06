#include "Renderer.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <utility>

namespace {

struct BoardLayout {
    float boardX;
    float boardY;
    float squareSize;
    float hudX;
    float hudW;
};

BoardLayout computeBoardLayout(float w, float h) {
    const float hudW = 240.f;
    const float boardSize = std::max(320.f, std::min(w - hudW, h));
    const float boardX = std::max(0.f, (w - (boardSize + hudW)) * 0.5f);
    const float boardY = (h - boardSize) * 0.5f;
    return {boardX, boardY, boardSize / 8.f, boardX + boardSize, hudW};
}

sf::FloatRect actionPairRect(float w, float y, int index) {
    const float btnW = 210.f;
    const float gap = 24.f;
    const float startX = (w - (btnW * 2.f + gap)) * 0.5f;
    return {{startX + static_cast<float>(index) * (btnW + gap), y}, {btnW, 56.f}};
}

sf::FloatRect modeButtonRect(float w, float h, int index) {
    return {{(w - 360.f) * 0.5f, h * 0.36f + static_cast<float>(index) * 104.f}, {360.f, 78.f}};
}

sf::FloatRect optionSlotRect(float w, float y, int index, int totalCount) {
    const float areaX = w * 0.5f - 28.f;
    const float areaW = 280.f;
    const float gap = 8.f;
    const float slotW = (areaW - gap * static_cast<float>(totalCount - 1)) / static_cast<float>(totalCount);
    return {{areaX + static_cast<float>(index) * (slotW + gap), y}, {slotW, 42.f}};
}

sf::FloatRect presetButtonRect(float w, float h, int index) {
    const float btnW = 230.f;
    const float btnH = 74.f;
    const float gap = 20.f;
    const float startX = (w - (btnW * 2.f + gap)) * 0.5f;
    return {{startX + static_cast<float>(index % 2) * (btnW + gap),
             h * 0.30f + static_cast<float>(index / 2) * (btnH + gap)},
            {btnW, btnH}};
}

sf::FloatRect presetsBackRect(float w, float h) {
    return {{(w - 200.f) * 0.5f, h * 0.30f + 294.f}, {200.f, 52.f}};
}

sf::FloatRect stepperRect(float w, float h, int row, bool isPlus) {
    return {{w * 0.5f + (isPlus ? 188.f : 20.f), h * 0.34f + static_cast<float>(row) * 86.f}, {52.f, 48.f}};
}

sf::FloatRect hudButtonRect(const BoardLayout& layout, float y) {
    return {{layout.hudX + 20.f, y}, {layout.hudW - 40.f, 44.f}};
}

sf::FloatRect promoOptionRect(const BoardLayout& layout, int index) {
    const float boxW = layout.squareSize * 2.2f;
    const float boxH = layout.squareSize * 0.78f;
    const float x = layout.boardX + (layout.squareSize * 8.f - boxW) * 0.5f;
    const float y = layout.boardY + layout.squareSize * 2.f + static_cast<float>(index) * layout.squareSize * 0.9f;
    return {{x, y}, {boxW, boxH}};
}

const char* difficultyLabel(int depth) {
    switch (depth) {
        case 2:  return "Easy";
        case 3:  return "Med";
        case 4:  return "Hard";
        default: return "Max";
    }
}

enum class TextAlign { Left, Center, Right };

void drawText(sf::RenderWindow& window,
              const sf::Font& font,
              const std::string& str,
              unsigned int size,
              const sf::Color& color,
              float x,
              float y,
              TextAlign align = TextAlign::Left) {
    sf::Text text(font);
    text.setString(str);
    text.setCharacterSize(size);
    text.setFillColor(color);
    const auto bounds = text.getLocalBounds();
    float drawX = x;
    if (align == TextAlign::Center) {
        drawX = x - bounds.size.x * 0.5f - bounds.position.x;
    } else if (align == TextAlign::Right) {
        drawX = x - bounds.size.x - bounds.position.x;
    }
    text.setPosition({drawX, y});
    window.draw(text);
}

void drawButton(sf::RenderWindow& window,
                const sf::Font& font,
                const sf::FloatRect& rect,
                const std::string& label,
                unsigned int fontSize,
                const sf::Color& fillColor,
                const sf::Color& textColor = sf::Color::White) {
    sf::RectangleShape box(rect.size);
    box.setPosition(rect.position);
    box.setFillColor(fillColor);
    box.setOutlineColor(sf::Color(90, 96, 108));
    box.setOutlineThickness(1.5f);
    window.draw(box);

    sf::Text text(font);
    text.setString(label);
    text.setCharacterSize(fontSize);
    text.setFillColor(textColor);
    const auto tb = text.getLocalBounds();
    text.setPosition({rect.position.x + (rect.size.x - tb.size.x) * 0.5f - tb.position.x,
                      rect.position.y + (rect.size.y - tb.size.y) * 0.5f - tb.position.y});
    window.draw(text);
}

float matchSetupActionY(float h, const MatchConfig& cfg) {
    const int rows = (cfg.mode == GameMode::VsBot ? 4 : 2) + (cfg.hintsEnabled ? 1 : 0);
    return h * 0.28f + (38.f + static_cast<float>(rows) * 58.f) + 22.f;
}

void drawBoardSection(sf::RenderWindow& window,
                      const sf::Font& font,
                      const std::unordered_map<char, sf::Texture>& textures,
                      const Game& game,
                      const BoardLayout& layout) {
    const Board& board = game.getBoard();
    const float sq = layout.squareSize;
    const Color turn = game.getCurrentTurn();
    const bool inCheck = game.isCurrentSideInCheck();
    const int checkedRow = board.getKingRow(turn);
    const int checkedCol = board.getKingCol(turn);

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            sf::RectangleShape tile({sq, sq});
            tile.setPosition({layout.boardX + col * sq, layout.boardY + row * sq});
            if (row == game.getSelectedRow() && col == game.getSelectedCol()) {
                tile.setFillColor({246, 246, 105});
            } else {
                tile.setFillColor(((row + col) % 2 == 0) ? sf::Color(240, 217, 181) : sf::Color(181, 136, 99));
            }
            window.draw(tile);

            if (inCheck && row == checkedRow && col == checkedCol) {
                sf::RectangleShape checkGlow({sq, sq});
                checkGlow.setPosition(tile.getPosition());
                checkGlow.setFillColor({220, 40, 40, 150});
                window.draw(checkGlow);
            }
        }
    }

    if (game.getHasLastMove()) {
        const Move last = game.getLastMove();
        sf::RectangleShape highlight({sq, sq});
        highlight.setFillColor({255, 255, 0, 90});
        highlight.setPosition({layout.boardX + last.fromCol * sq, layout.boardY + last.fromRow * sq});
        window.draw(highlight);
        highlight.setPosition({layout.boardX + last.toCol * sq, layout.boardY + last.toRow * sq});
        window.draw(highlight);
    }

    if (game.getHasHint()) {
        const Move hint = game.getHintMove();
        sf::RectangleShape hintBox({sq, sq});
        hintBox.setFillColor({50, 190, 255, 115});
        hintBox.setOutlineColor({40, 210, 255, 230});
        hintBox.setOutlineThickness(-4.f);
        hintBox.setPosition({layout.boardX + hint.fromCol * sq, layout.boardY + hint.fromRow * sq});
        window.draw(hintBox);
        hintBox.setPosition({layout.boardX + hint.toCol * sq, layout.boardY + hint.toRow * sq});
        window.draw(hintBox);
    }

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            const auto piece = board.getPiece(row, col);
            if (!piece) continue;
            const auto it = textures.find(piece->getSymbol());
            if (it == textures.end() || it->second.getSize().x == 0) continue;

            sf::Sprite sprite(it->second);
            const auto texSize = it->second.getSize();
            sprite.setScale({sq * 0.88f / texSize.x, sq * 0.88f / texSize.y});
            sprite.setPosition({layout.boardX + col * sq + sq * 0.06f, layout.boardY + row * sq + sq * 0.06f});
            window.draw(sprite);
        }
    }

    bool drawnTarget[8][8] = {};
    for (const auto& move : game.getHighlightedMoves()) {
        if (drawnTarget[move.toRow][move.toCol]) continue;
        drawnTarget[move.toRow][move.toCol] = true;

        const auto srcPiece = board.getPiece(move.fromRow, move.fromCol);
        const bool isEp = (move.fromCol != move.toCol) && srcPiece &&
                          (srcPiece->getSymbol() == 'P' || srcPiece->getSymbol() == 'p') &&
                          board.isEmpty(move.toRow, move.toCol);

        if (board.getPiece(move.toRow, move.toCol) != nullptr || isEp) {
            sf::RectangleShape ring({sq, sq});
            ring.setPosition({layout.boardX + move.toCol * sq, layout.boardY + move.toRow * sq});
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineColor({40, 180, 70, 210});
            ring.setOutlineThickness(-5.f);
            window.draw(ring);
        } else {
            const float radius = sq * 0.16f;
            sf::CircleShape dot(radius);
            dot.setFillColor({40, 180, 70, 180});
            dot.setPosition({layout.boardX + move.toCol * sq + sq * 0.5f - radius,
                             layout.boardY + move.toRow * sq + sq * 0.5f - radius});
            window.draw(dot);
        }
    }

    if (game.isPromotionPending()) {
        static const std::array<const char*, 4> names = {"Queen", "Rook", "Bishop", "Knight"};
        for (int i = 0; i < 4; ++i) {
            drawButton(window, font, promoOptionRect(layout, i), names[i],
                       static_cast<unsigned int>(sq * 0.28f), {43, 251, 167}, sf::Color::Black);
        }
    }

    if (game.getStatus() != GameStatus::Ongoing) {
        const float boardSize = sq * 8.f;
        sf::RectangleShape banner({boardSize * 0.8f, sq * 1.4f});
        banner.setPosition({layout.boardX + boardSize * 0.1f, layout.boardY + boardSize * 0.41f});
        banner.setFillColor({20, 20, 24, 220});
        banner.setOutlineColor({240, 217, 181});
        banner.setOutlineThickness(2.f);
        window.draw(banner);

        drawText(window, font, game.getStatusText(), static_cast<unsigned int>(sq * 0.34f), sf::Color::White,
                 layout.boardX + boardSize * 0.5f, banner.getPosition().y + sq * 0.28f, TextAlign::Center);
        drawText(window, font, "Press R or click New Game", static_cast<unsigned int>(sq * 0.2f), {200, 200, 200},
                 layout.boardX + boardSize * 0.5f, banner.getPosition().y + sq * 0.85f, TextAlign::Center);
    }
}

void drawHudSection(sf::RenderWindow& window,
                    const sf::Font& font,
                    const Game& game,
                    const BoardLayout& layout,
                    float h) {
    const MatchConfig& cfg = game.getConfig();
    const Color turn = game.getCurrentTurn();

    sf::RectangleShape panel({layout.hudW, h});
    panel.setPosition({layout.hudX, 0.f});
    panel.setFillColor({32, 34, 38});
    window.draw(panel);

    drawText(window, font, "SHATRANJ", 30, {240, 217, 181}, layout.hudX + layout.hudW * 0.5f, 22.f, TextAlign::Center);

    const int materialAdvantage = game.getMaterialAdvantage();
    auto drawClockCard = [&](Color side, const char* baseLabel, float y) {
        const bool active = (game.getStatus() == GameStatus::Ongoing && turn == side);
        sf::RectangleShape card({layout.hudW - 40.f, 88.f});
        card.setPosition({layout.hudX + 20.f, y});
        card.setFillColor(side == Color::White ? sf::Color(235, 232, 224) : sf::Color(52, 54, 60));
        card.setOutlineThickness(active ? 3.f : 1.f);
        card.setOutlineColor(active ? sf::Color(70, 200, 110) : sf::Color(90, 92, 98));
        window.draw(card);

        const sf::Color textColor = (side == Color::White) ? sf::Color(25, 25, 25) : sf::Color(240, 240, 240);
        std::string labelStr = baseLabel;
        if (cfg.mode == GameMode::VsBot && game.getBotColor() == side) {
            labelStr += std::string(" (Bot ") + difficultyLabel(cfg.botDepth) + ")";
        }
        drawText(window, font, labelStr, 17, textColor, layout.hudX + 34.f, y + 10.f);

        const int lead = (side == Color::White) ? materialAdvantage : -materialAdvantage;
        if (lead > 0) {
            drawText(window, font, "+" + std::to_string(lead), 18,
                     side == Color::White ? sf::Color(35, 125, 65) : sf::Color(110, 220, 140),
                     layout.hudX + layout.hudW - 34.f, y + 10.f, TextAlign::Right);
        }

        drawText(window, font, game.getClock().getFormattedTime(side), 32,
                 game.getClock().isFlagged(side) ? sf::Color(220, 60, 60) : textColor,
                 layout.hudX + 34.f, y + 38.f);
    };

    drawClockCard(Color::Black, "BLACK", 84.f);
    drawText(window, font, game.getStatusText(), 17, {245, 210, 120}, layout.hudX + layout.hudW * 0.5f, 202.f, TextAlign::Center);
    drawClockCard(Color::White, "WHITE", 248.f);

    float whiteRatio = 0.5f;
    std::string evalLabel = "Eval: 0.0";
    if (game.getStatus() == GameStatus::Checkmate || game.getStatus() == GameStatus::Resigned) {
        const bool whiteWon = (game.getWinner() == Color::White);
        whiteRatio = whiteWon ? 1.f : 0.f;
        evalLabel = whiteWon ? "Eval: +# (White)" : "Eval: -# (Black)";
    } else if (game.getStatus() != GameStatus::Stalemate &&
               game.getStatus() != GameStatus::InsufficientMaterial &&
               game.getStatus() != GameStatus::DrawAgreed) {
        const double pawns = static_cast<double>(game.getEvalCentipawns()) / 100.0;
        whiteRatio = static_cast<float>(0.5 + std::clamp(pawns, -10.0, 10.0) / 20.0);
        if (std::abs(pawns) >= 0.05) {
            char buf[32];
            std::snprintf(buf, sizeof(buf), "Eval: %+.1f", pawns);
            evalLabel = buf;
        }
    }

    const float barW = layout.hudW - 40.f;
    const float barX = layout.hudX + 20.f;
    drawText(window, font, evalLabel, 18, {225, 228, 234}, barX, 366.f);

    sf::RectangleShape barBg({barW, 14.f});
    barBg.setPosition({barX, 396.f});
    barBg.setFillColor({28, 28, 32});
    barBg.setOutlineColor({95, 100, 110});
    barBg.setOutlineThickness(1.5f);
    window.draw(barBg);

    sf::RectangleShape barWhite({barW * whiteRatio, 14.f});
    barWhite.setPosition({barX, 396.f});
    barWhite.setFillColor({235, 232, 224});
    window.draw(barWhite);

    if (game.getStatus() == GameStatus::Ongoing) {
        if (game.isDrawOffered()) {
            drawButton(window, font, hudButtonRect(layout, h - 120.f), "Accept Draw", 18, {70, 140, 95});
            drawButton(window, font, hudButtonRect(layout, h - 68.f), "Decline Draw", 18, {150, 75, 75});
        } else {
            if (cfg.hintsEnabled) {
                drawButton(window, font, hudButtonRect(layout, h - 224.f), "Hint (H)", 18, {45, 125, 165});
            }
            if (cfg.undoEnabled) {
                drawButton(window, font, hudButtonRect(layout, h - 172.f), "Undo (U)", 18,
                           game.canUndo() ? sf::Color(110, 95, 70) : sf::Color(50, 54, 62),
                           game.canUndo() ? sf::Color::White : sf::Color(130, 134, 142));
            }
            drawButton(window, font, hudButtonRect(layout, h - 120.f), "Offer Draw", 18, {90, 96, 112});
            drawButton(window, font, hudButtonRect(layout, h - 68.f), "Resign", 18, {155, 65, 65});
        }
    } else {
        if (cfg.undoEnabled && game.canUndo()) {
            drawButton(window, font, hudButtonRect(layout, h - 172.f), "Undo (U)", 18, {110, 95, 70});
        }
        drawButton(window, font, hudButtonRect(layout, h - 120.f), "New Game (R)", 18, {70, 130, 180});
        drawButton(window, font, hudButtonRect(layout, h - 68.f), "Main Menu", 18, {82, 86, 94});
    }
}

}

Renderer::Renderer()
    : window(sf::VideoMode({1040, 800}), "Shatranj", sf::Style::Default),
      screenMode(ScreenMode::ModeSelect) {
    window.setFramerateLimit(60);
    loadAssets();
}

void Renderer::loadAssets() {
    if (!font.openFromFile("ALGER.TTF")) {
        std::cerr << "Warning: failed to load ALGER.TTF\n";
    }

    static const std::array<std::pair<char, const char*>, 12> files = {{
        {'P', "assets/whitePawn.png"},   {'N', "assets/whiteKnight.png"},
        {'B', "assets/whiteBishop.png"}, {'R', "assets/whiteRook.png"},
        {'Q', "assets/whiteQueen.png"},  {'K', "assets/whiteKing.png"},
        {'p', "assets/blackPawn.png"},   {'n', "assets/blackKnight.png"},
        {'b', "assets/blackBishop.png"}, {'r', "assets/blackRook.png"},
        {'q', "assets/blackQueen.png"},  {'k', "assets/blackKing.png"}
    }};

    for (const auto& [symbol, path] : files) {
        if (!textures[symbol].loadFromFile(path)) {
            std::cerr << "Warning: failed to load " << path << '\n';
        }
    }
}

void Renderer::processEvents(Game& game) {
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        } else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            window.setView(sf::View(sf::FloatRect({0.f, 0.f}, {static_cast<float>(resized->size.x), static_cast<float>(resized->size.y)})));
        } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (screenMode == ScreenMode::Playing) {
                if (key->code == sf::Keyboard::Key::R && game.getStatus() != GameStatus::Ongoing) {
                    game.reset();
                } else if (key->code == sf::Keyboard::Key::U || key->code == sf::Keyboard::Key::Z) {
                    game.undoMove();
                } else if (key->code == sf::Keyboard::Key::H) {
                    game.requestHint();
                }
            }
        } else if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (click->button == sf::Mouse::Button::Left) {
                handleMouseClick(game, click->position.x, click->position.y);
            }
        }
    }
}

void Renderer::handleMouseClick(Game& game, int mouseX, int mouseY) {
    const sf::Vector2f pos = window.mapPixelToCoords({mouseX, mouseY});
    const float w = static_cast<float>(window.getSize().x);
    const float h = static_cast<float>(window.getSize().y);

    if (screenMode == ScreenMode::ModeSelect) {
        if (modeButtonRect(w, h, 0).contains(pos)) {
            draftConfig.mode = GameMode::TwoPlayer;
            screenMode = ScreenMode::MatchSetup;
        } else if (modeButtonRect(w, h, 1).contains(pos)) {
            draftConfig.mode = GameMode::VsBot;
            screenMode = ScreenMode::MatchSetup;
        }
        return;
    }

    if (screenMode == ScreenMode::MatchSetup) {
        const bool vsBot = (draftConfig.mode == GameMode::VsBot);
        int row = 0;
        auto nextRowY = [&]() { return h * 0.31f + static_cast<float>(row++) * 58.f; };

        if (vsBot) {
            const float colorY = nextRowY();
            if (optionSlotRect(w, colorY, 0, 2).contains(pos)) { draftConfig.humanSide = Color::White; return; }
            if (optionSlotRect(w, colorY, 1, 2).contains(pos)) { draftConfig.humanSide = Color::Black; return; }

            const float diffY = nextRowY();
            for (int i = 0; i < 4; ++i) {
                if (optionSlotRect(w, diffY, i, 4).contains(pos)) { draftConfig.botDepth = 2 + i; return; }
            }
        }

        const float undoY = nextRowY();
        if (optionSlotRect(w, undoY, 0, 2).contains(pos)) { draftConfig.undoEnabled = true; return; }
        if (optionSlotRect(w, undoY, 1, 2).contains(pos)) { draftConfig.undoEnabled = false; return; }

        const float hintY = nextRowY();
        if (optionSlotRect(w, hintY, 0, 2).contains(pos)) { draftConfig.hintsEnabled = true; return; }
        if (optionSlotRect(w, hintY, 1, 2).contains(pos)) { draftConfig.hintsEnabled = false; return; }

        if (draftConfig.hintsEnabled) {
            const float strengthY = nextRowY();
            for (int i = 0; i < 3; ++i) {
                if (optionSlotRect(w, strengthY, i, 3).contains(pos)) { draftConfig.hintDepth = 2 + i; return; }
            }
        }

        const float actionY = matchSetupActionY(h, draftConfig);
        if (actionPairRect(w, actionY, 0).contains(pos)) {
            screenMode = ScreenMode::ModeSelect;
        } else if (actionPairRect(w, actionY, 1).contains(pos)) {
            screenMode = ScreenMode::TimerPresets;
        }
        return;
    }

    if (screenMode == ScreenMode::TimerPresets) {
        static constexpr std::array<std::pair<int, int>, 5> presets = {{
            {1, 0}, {3, 2}, {5, 2}, {10, 0}, {0, 0}
        }};
        for (int i = 0; i < 5; ++i) {
            if (presetButtonRect(w, h, i).contains(pos)) {
                const auto [mins, inc] = presets[i];
                draftConfig.whiteMinutes = draftConfig.blackMinutes = mins;
                draftConfig.incrementSeconds = inc;
                game.startMatch(draftConfig);
                screenMode = ScreenMode::Playing;
                return;
            }
        }
        if (presetButtonRect(w, h, 5).contains(pos)) {
            screenMode = ScreenMode::CustomTimer;
        } else if (presetsBackRect(w, h).contains(pos)) {
            screenMode = ScreenMode::MatchSetup;
        }
        return;
    }

    if (screenMode == ScreenMode::CustomTimer) {
        struct StepperTarget { int* value; int minVal; int maxVal; };
        const std::array<StepperTarget, 3> targets = {{
            {&draftConfig.whiteMinutes, 0, 60},
            {&draftConfig.blackMinutes, 0, 60},
            {&draftConfig.incrementSeconds, 0, 30}
        }};
        for (int i = 0; i < 3; ++i) {
            if (stepperRect(w, h, i, false).contains(pos)) {
                *targets[i].value = std::max(targets[i].minVal, *targets[i].value - 1);
                return;
            }
            if (stepperRect(w, h, i, true).contains(pos)) {
                *targets[i].value = std::min(targets[i].maxVal, *targets[i].value + 1);
                return;
            }
        }
        const float actionY = h * 0.34f + 284.f;
        if (actionPairRect(w, actionY, 0).contains(pos)) {
            screenMode = ScreenMode::TimerPresets;
        } else if (actionPairRect(w, actionY, 1).contains(pos)) {
            game.startMatch(draftConfig);
            screenMode = ScreenMode::Playing;
        }
        return;
    }

    const MatchConfig& cfg = game.getConfig();
    const BoardLayout layout = computeBoardLayout(w, h);
    if (game.getStatus() == GameStatus::Ongoing) {
        if (game.isDrawOffered()) {
            if (hudButtonRect(layout, h - 120.f).contains(pos)) { game.respondDraw(true); return; }
            if (hudButtonRect(layout, h - 68.f).contains(pos)) { game.respondDraw(false); return; }
        } else {
            if (cfg.hintsEnabled && hudButtonRect(layout, h - 224.f).contains(pos)) { game.requestHint(); return; }
            if (cfg.undoEnabled && hudButtonRect(layout, h - 172.f).contains(pos)) { game.undoMove(); return; }
            if (hudButtonRect(layout, h - 120.f).contains(pos)) { game.offerDraw(); return; }
            if (hudButtonRect(layout, h - 68.f).contains(pos)) { game.resign(); return; }
        }
    } else {
        if (cfg.undoEnabled && game.canUndo() && hudButtonRect(layout, h - 172.f).contains(pos)) {
            game.undoMove();
            return;
        }
        if (hudButtonRect(layout, h - 120.f).contains(pos)) { game.reset(); return; }
        if (hudButtonRect(layout, h - 68.f).contains(pos)) { screenMode = ScreenMode::ModeSelect; return; }
    }

    if (game.isPromotionPending()) {
        static constexpr std::array<char, 4> choices = {'Q', 'R', 'B', 'N'};
        for (int i = 0; i < 4; ++i) {
            if (promoOptionRect(layout, i).contains(pos)) {
                game.choosePromotion(choices[i]);
                return;
            }
        }
        return;
    }

    const int row = static_cast<int>((pos.y - layout.boardY) / layout.squareSize);
    const int col = static_cast<int>((pos.x - layout.boardX) / layout.squareSize);
    if (pos.x >= layout.boardX && pos.y >= layout.boardY && row >= 0 && row < 8 && col >= 0 && col < 8) {
        game.selectSquare(row, col);
    }
}

void Renderer::drawSetupScreen(float w, float h) {
    drawText(window, font, "SHATRANJ", 54, {240, 217, 181}, w * 0.5f, h * 0.08f, TextAlign::Center);

    const char* subtitle = "Select Time Control";
    if (screenMode == ScreenMode::ModeSelect) subtitle = "Select Game Mode";
    else if (screenMode == ScreenMode::MatchSetup) subtitle = "Match Setup";
    else if (screenMode == ScreenMode::CustomTimer) subtitle = "Custom Time Control";
    drawText(window, font, subtitle, 23, {200, 205, 215}, w * 0.5f, h * 0.18f, TextAlign::Center);

    if (screenMode == ScreenMode::ModeSelect) {
        drawButton(window, font, modeButtonRect(w, h, 0), "2 Players", 24, {55, 95, 138});
        drawButton(window, font, modeButtonRect(w, h, 1), "vs Bot", 24, {74, 128, 92});
        return;
    }

    auto drawCard = [&](float width, float height, float y) {
        sf::RectangleShape card({width, height});
        card.setPosition({(w - width) * 0.5f, y});
        card.setFillColor({34, 38, 46});
        card.setOutlineColor({90, 96, 108});
        card.setOutlineThickness(1.5f);
        window.draw(card);
    };

    if (screenMode == ScreenMode::MatchSetup) {
        const bool vsBot = (draftConfig.mode == GameMode::VsBot);
        const int totalRows = (vsBot ? 4 : 2) + (draftConfig.hintsEnabled ? 1 : 0);
        const float cardH = 38.f + static_cast<float>(totalRows) * 58.f;
        drawCard(560.f, cardH, h * 0.28f);

        int row = 0;
        auto drawToggleRow = [&](const char* label, const std::vector<std::string>& opts, int activeIdx) {
            const float y = h * 0.31f + static_cast<float>(row++) * 58.f;
            drawText(window, font, label, 20, sf::Color::White, w * 0.5f - 252.f, y + 8.f);
            const int n = static_cast<int>(opts.size());
            for (int i = 0; i < n; ++i) {
                drawButton(window, font, optionSlotRect(w, y, i, n), opts[i], 18,
                           (i == activeIdx) ? sf::Color(70, 140, 95) : sf::Color(68, 74, 86));
            }
        };

        if (vsBot) {
            drawToggleRow("Play As", {"White", "Black"}, draftConfig.humanSide == Color::White ? 0 : 1);
            drawToggleRow("Difficulty", {"Easy", "Med", "Hard", "Max"}, draftConfig.botDepth - 2);
        }
        drawToggleRow("Undo", {"ON", "OFF"}, draftConfig.undoEnabled ? 0 : 1);
        drawToggleRow("Hints", {"ON", "OFF"}, draftConfig.hintsEnabled ? 0 : 1);
        if (draftConfig.hintsEnabled) {
            drawToggleRow("Hint Strength", {"Low", "Med", "High"}, draftConfig.hintDepth - 2);
        }

        const float actionY = matchSetupActionY(h, draftConfig);
        drawButton(window, font, actionPairRect(w, actionY, 0), "Back", 20, {82, 86, 94});
        drawButton(window, font, actionPairRect(w, actionY, 1), "Next: Timer", 20, {55, 95, 138});
        return;
    }

    if (screenMode == ScreenMode::TimerPresets) {
        static const std::array<const char*, 6> labels = {
            "1 Min (1+0)", "3 Min (3+2)", "5 Min (5+2)", "10 Min (10+0)", "Infinite", "Custom"
        };
        for (int i = 0; i < 6; ++i) {
            const sf::Color color = (i == 5) ? sf::Color(74, 128, 92) : (i == 4 ? sf::Color(98, 86, 130) : sf::Color(55, 95, 138));
            drawButton(window, font, presetButtonRect(w, h, i), labels[i], 21, color);
        }
        drawButton(window, font, presetsBackRect(w, h), "Back", 19, {82, 86, 94});
        return;
    }

    drawCard(540.f, 290.f, h * 0.30f);
    auto fmtMinutes = [](int mins) { return (mins == 0) ? std::string("Inf") : (std::to_string(mins) + " min"); };
    const std::array<std::pair<const char*, std::string>, 3> rows = {{
        {"White Time", fmtMinutes(draftConfig.whiteMinutes)},
        {"Black Time", fmtMinutes(draftConfig.blackMinutes)},
        {"Increment", std::to_string(draftConfig.incrementSeconds) + " sec"}
    }};
    for (int i = 0; i < 3; ++i) {
        const float y = h * 0.34f + static_cast<float>(i) * 86.f;
        drawText(window, font, rows[i].first, 22, sf::Color::White, w * 0.5f - 235.f, y + 10.f);
        drawButton(window, font, stepperRect(w, h, i, false), "-", 24, {68, 74, 86});
        drawText(window, font, rows[i].second, 22, {240, 217, 181}, w * 0.5f + 130.f, y + 10.f, TextAlign::Center);
        drawButton(window, font, stepperRect(w, h, i, true), "+", 24, {68, 74, 86});
    }

    const float actionY = h * 0.34f + 284.f;
    drawButton(window, font, actionPairRect(w, actionY, 0), "Back", 20, {82, 86, 94});
    drawButton(window, font, actionPairRect(w, actionY, 1), "Start Match", 20, {70, 140, 95});
}

void Renderer::drawGameScreen(const Game& game, float w, float h) {
    const BoardLayout layout = computeBoardLayout(w, h);
    drawBoardSection(window, font, textures, game, layout);
    drawHudSection(window, font, game, layout, h);
}

void Renderer::draw(const Game& game) {
    window.clear({24, 26, 30});
    const float w = static_cast<float>(window.getSize().x);
    const float h = static_cast<float>(window.getSize().y);
    if (screenMode != ScreenMode::Playing) {
        drawSetupScreen(w, h);
    } else {
        drawGameScreen(game, w, h);
    }
    window.display();
}
