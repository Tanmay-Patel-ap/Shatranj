#include "Renderer.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <utility>

Renderer::Renderer()
    : window(sf::VideoMode({1040, 800}), "Shatranj", sf::Style::Default),
      screenMode(ScreenMode::TimerPresets),
      customWhiteMin(5),
      customBlackMin(5),
      customIncSec(2) {
    window.setFramerateLimit(60);
    loadAssets();
}

void Renderer::loadAssets() {
    if (!font.openFromFile("ALGER.TTF")) {
        std::cerr << "Warning: failed to load ALGER.TTF\n";
    }

    static const std::array<std::pair<char, const char*>, 12> files = {{
        {'P', "assets/whitePawn.png"},
        {'N', "assets/whiteKnight.png"},
        {'B', "assets/whiteBishop.png"},
        {'R', "assets/whiteRook.png"},
        {'Q', "assets/whiteQueen.png"},
        {'K', "assets/whiteKing.png"},
        {'p', "assets/blackPawn.png"},
        {'n', "assets/blackKnight.png"},
        {'b', "assets/blackBishop.png"},
        {'r', "assets/blackRook.png"},
        {'q', "assets/blackQueen.png"},
        {'k', "assets/blackKing.png"}
    }};

    for (const auto& [symbol, path] : files) {
        if (!textures[symbol].loadFromFile(path)) {
            std::cerr << "Warning: failed to load " << path << '\n';
        }
    }
}

Renderer::Layout Renderer::computeLayout() const {
    const float w = static_cast<float>(window.getSize().x);
    const float h = static_cast<float>(window.getSize().y);
    const float hudW = 240.f;
    const float boardSize = std::max(320.f, std::min(w - hudW, h));
    const float totalW = boardSize + hudW;
    const float boardX = std::max(0.f, (w - totalW) * 0.5f);
    const float boardY = (h - boardSize) * 0.5f;
    return {boardX, boardY, boardSize / 8.f, boardX + boardSize, hudW, w, h};
}

sf::FloatRect Renderer::getUndoButtonRect(const Layout& layout) const {
    return {{layout.hudX + 20.f, layout.windowH - 136.f}, {layout.hudW - 40.f, 48.f}};
}

sf::FloatRect Renderer::getNewGameButtonRect(const Layout& layout) const {
    return {{layout.hudX + 20.f, layout.windowH - 76.f}, {layout.hudW - 40.f, 48.f}};
}

sf::FloatRect Renderer::getPromotionOptionRect(const Layout& layout, int index) const {
    const float boxW = layout.squareSize * 2.2f;
    const float boxH = layout.squareSize * 0.78f;
    const float x = layout.boardX + (layout.squareSize * 8.f - boxW) * 0.5f;
    const float y = layout.boardY + layout.squareSize * 2.f + static_cast<float>(index) * layout.squareSize * 0.9f;
    return {{x, y}, {boxW, boxH}};
}

sf::FloatRect Renderer::getPresetRect(const Layout& layout, int index) const {
    const float btnW = 230.f;
    const float btnH = 82.f;
    const float gap = 24.f;
    const float startX = (layout.windowW - (btnW * 2.f + gap)) * 0.5f;
    const float startY = layout.windowH * 0.34f;
    const int col = index % 2;
    const int row = index / 2;
    return {{startX + static_cast<float>(col) * (btnW + gap),
             startY + static_cast<float>(row) * (btnH + gap)},
            {btnW, btnH}};
}

sf::FloatRect Renderer::getCustomButtonRect(const Layout& layout) const {
    const float btnW = 484.f;
    const float btnH = 72.f;
    const float startX = (layout.windowW - btnW) * 0.5f;
    const float y = layout.windowH * 0.34f + 2.f * (82.f + 24.f) + 8.f;
    return {{startX, y}, {btnW, btnH}};
}

sf::FloatRect Renderer::getStepperButtonRect(const Layout& layout, int row, bool isPlus) const {
    const float centerX = layout.windowW * 0.5f;
    const float x = centerX + (isPlus ? 188.f : 20.f);
    const float y = layout.windowH * 0.34f + static_cast<float>(row) * 86.f;
    return {{x, y}, {52.f, 48.f}};
}

sf::FloatRect Renderer::getCustomActionRect(const Layout& layout, int index) const {
    const float btnW = 210.f;
    const float btnH = 58.f;
    const float gap = 24.f;
    const float startX = (layout.windowW - (btnW * 2.f + gap)) * 0.5f;
    const float y = layout.windowH * 0.34f + 3.f * 86.f + 26.f;
    return {{startX + static_cast<float>(index) * (btnW + gap), y}, {btnW, btnH}};
}

void Renderer::drawButton(const sf::FloatRect& rect,
                          const std::string& label,
                          unsigned int fontSize,
                          const sf::Color& fillColor,
                          const sf::Color& textColor) {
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

void Renderer::processEvents(Game& game) {
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        } else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            const sf::FloatRect visibleArea(
                {0.f, 0.f},
                {static_cast<float>(resized->size.x), static_cast<float>(resized->size.y)});
            window.setView(sf::View(visibleArea));
        } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (screenMode == ScreenMode::Playing && key->code == sf::Keyboard::Key::R) {
                game.reset();
            } else if (screenMode == ScreenMode::Playing &&
                       (key->code == sf::Keyboard::Key::U || key->code == sf::Keyboard::Key::Z)) {
                game.undoMove();
            }
        } else if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (click->button == sf::Mouse::Button::Left) {
                handleMouseClick(game, click->position.x, click->position.y);
            }
        }
    }
}

void Renderer::handleSetupClick(Game& game, const sf::Vector2f& pos, const Layout& layout) {
    if (screenMode == ScreenMode::TimerPresets) {
        static constexpr std::array<std::pair<int, int>, 4> presets = {{
            {1, 0}, {3, 2}, {5, 2}, {10, 0}
        }};
        for (int i = 0; i < 4; ++i) {
            if (getPresetRect(layout, i).contains(pos)) {
                const auto [mins, inc] = presets[i];
                customWhiteMin = mins;
                customBlackMin = mins;
                customIncSec = inc;
                game.setTimeControl(mins, mins, inc);
                screenMode = ScreenMode::Playing;
                return;
            }
        }
        if (getCustomButtonRect(layout).contains(pos)) {
            screenMode = ScreenMode::CustomTimer;
        }
        return;
    }

    if (screenMode == ScreenMode::CustomTimer) {
        if (getStepperButtonRect(layout, 0, false).contains(pos)) {
            customWhiteMin = std::max(1, customWhiteMin - 1);
            return;
        }
        if (getStepperButtonRect(layout, 0, true).contains(pos)) {
            customWhiteMin = std::min(60, customWhiteMin + 1);
            return;
        }
        if (getStepperButtonRect(layout, 1, false).contains(pos)) {
            customBlackMin = std::max(1, customBlackMin - 1);
            return;
        }
        if (getStepperButtonRect(layout, 1, true).contains(pos)) {
            customBlackMin = std::min(60, customBlackMin + 1);
            return;
        }
        if (getStepperButtonRect(layout, 2, false).contains(pos)) {
            customIncSec = std::max(0, customIncSec - 1);
            return;
        }
        if (getStepperButtonRect(layout, 2, true).contains(pos)) {
            customIncSec = std::min(30, customIncSec + 1);
            return;
        }
        if (getCustomActionRect(layout, 0).contains(pos)) {
            screenMode = ScreenMode::TimerPresets;
            return;
        }
        if (getCustomActionRect(layout, 1).contains(pos)) {
            game.setTimeControl(customWhiteMin, customBlackMin, customIncSec);
            screenMode = ScreenMode::Playing;
            return;
        }
    }
}

void Renderer::handleMouseClick(Game& game, int mouseX, int mouseY) {
    const sf::Vector2f pos = window.mapPixelToCoords({mouseX, mouseY});
    const Layout layout = computeLayout();

    if (screenMode != ScreenMode::Playing) {
        handleSetupClick(game, pos, layout);
        return;
    }

    if (getUndoButtonRect(layout).contains(pos)) {
        game.undoMove();
        return;
    }

    if (getNewGameButtonRect(layout).contains(pos)) {
        game.reset();
        return;
    }

    if (game.isPromotionPending()) {
        static constexpr std::array<char, 4> choices = {'Q', 'R', 'B', 'N'};
        for (int i = 0; i < 4; ++i) {
            if (getPromotionOptionRect(layout, i).contains(pos)) {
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

void Renderer::drawTimerSetup(const Layout& layout) {
    sf::Text title(font);
    title.setString("SHATRANJ");
    title.setCharacterSize(56);
    title.setFillColor(sf::Color(240, 217, 181));
    const auto tb = title.getLocalBounds();
    title.setPosition({(layout.windowW - tb.size.x) * 0.5f - tb.position.x, layout.windowH * 0.11f});
    window.draw(title);

    sf::Text sub(font);
    sub.setString(screenMode == ScreenMode::TimerPresets ? "Select Time Control" : "Custom Time Control");
    sub.setCharacterSize(24);
    sub.setFillColor(sf::Color(200, 205, 215));
    const auto sb = sub.getLocalBounds();
    sub.setPosition({(layout.windowW - sb.size.x) * 0.5f - sb.position.x, layout.windowH * 0.22f});
    window.draw(sub);

    if (screenMode == ScreenMode::TimerPresets) {
        static const std::array<const char*, 4> labels = {
            "1 Min (1+0)", "3 Min (3+2)", "5 Min (5+2)", "10 Min (10+0)"
        };
        for (int i = 0; i < 4; ++i) {
            drawButton(getPresetRect(layout, i), labels[i], 22, sf::Color(55, 95, 138));
        }
        drawButton(getCustomButtonRect(layout), "Custom (Separate White / Black)", 22, sf::Color(74, 128, 92));
        return;
    }

    const float panelW = 540.f;
    const float panelH = 290.f;
    sf::RectangleShape card({panelW, panelH});
    card.setPosition({(layout.windowW - panelW) * 0.5f, layout.windowH * 0.30f});
    card.setFillColor(sf::Color(34, 38, 46));
    card.setOutlineColor(sf::Color(90, 96, 108));
    card.setOutlineThickness(1.5f);
    window.draw(card);

    const std::array<std::pair<const char*, std::string>, 3> rows = {{
        {"White Time", std::to_string(customWhiteMin) + " min"},
        {"Black Time", std::to_string(customBlackMin) + " min"},
        {"Increment", std::to_string(customIncSec) + " sec"}
    }};

    const float centerX = layout.windowW * 0.5f;
    for (int i = 0; i < 3; ++i) {
        const float y = layout.windowH * 0.34f + static_cast<float>(i) * 86.f;

        sf::Text rowLabel(font);
        rowLabel.setString(rows[i].first);
        rowLabel.setCharacterSize(22);
        rowLabel.setFillColor(sf::Color::White);
        rowLabel.setPosition({centerX - 235.f, y + 10.f});
        window.draw(rowLabel);

        drawButton(getStepperButtonRect(layout, i, false), "-", 24, sf::Color(68, 74, 86));

        sf::Text valText(font);
        valText.setString(rows[i].second);
        valText.setCharacterSize(22);
        valText.setFillColor(sf::Color(240, 217, 181));
        const auto vb = valText.getLocalBounds();
        valText.setPosition({centerX + 80.f + (100.f - vb.size.x) * 0.5f - vb.position.x, y + 10.f});
        window.draw(valText);

        drawButton(getStepperButtonRect(layout, i, true), "+", 24, sf::Color(68, 74, 86));
    }

    drawButton(getCustomActionRect(layout, 0), "Back", 20, sf::Color(82, 86, 94));
    drawButton(getCustomActionRect(layout, 1), "Start Match", 20, sf::Color(70, 140, 95));
}

void Renderer::drawBoardAndPieces(const Game& game, const Layout& layout) {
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
                tile.setFillColor(sf::Color(246, 246, 105));
            } else if ((row + col) % 2 == 0) {
                tile.setFillColor(sf::Color(240, 217, 181));
            } else {
                tile.setFillColor(sf::Color(181, 136, 99));
            }
            window.draw(tile);

            if (inCheck && row == checkedRow && col == checkedCol) {
                sf::RectangleShape checkGlow({sq, sq});
                checkGlow.setPosition(tile.getPosition());
                checkGlow.setFillColor(sf::Color(220, 40, 40, 150));
                window.draw(checkGlow);
            }
        }
    }

    if (game.getHasLastMove()) {
        const Move& last = game.getLastMove();
        sf::RectangleShape highlight({sq, sq});
        highlight.setFillColor(sf::Color(255, 255, 0, 90));
        highlight.setPosition({layout.boardX + last.fromCol * sq, layout.boardY + last.fromRow * sq});
        window.draw(highlight);
        highlight.setPosition({layout.boardX + last.toCol * sq, layout.boardY + last.toRow * sq});
        window.draw(highlight);
    }

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            const auto piece = board.getPiece(row, col);
            if (!piece) {
                continue;
            }
            const auto it = textures.find(piece->getSymbol());
            if (it == textures.end() || it->second.getSize().x == 0) {
                continue;
            }
            sf::Sprite sprite(it->second);
            const auto texSize = it->second.getSize();
            sprite.setScale({sq * 0.88f / texSize.x, sq * 0.88f / texSize.y});
            sprite.setPosition({layout.boardX + col * sq + sq * 0.06f,
                                layout.boardY + row * sq + sq * 0.06f});
            window.draw(sprite);
        }
    }

    bool drawnTarget[8][8] = {};
    for (const auto& move : game.getHighlightedMoves()) {
        if (drawnTarget[move.toRow][move.toCol]) {
            continue;
        }
        drawnTarget[move.toRow][move.toCol] = true;

        const bool isEpCapture = (move.fromCol != move.toCol) &&
            board.getPiece(move.fromRow, move.fromCol) &&
            (board.getPiece(move.fromRow, move.fromCol)->getSymbol() == 'P' ||
             board.getPiece(move.fromRow, move.fromCol)->getSymbol() == 'p') &&
            board.isEmpty(move.toRow, move.toCol);

        if (board.getPiece(move.toRow, move.toCol) != nullptr || isEpCapture) {
            sf::RectangleShape ring({sq, sq});
            ring.setPosition({layout.boardX + move.toCol * sq, layout.boardY + move.toRow * sq});
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineColor(sf::Color(40, 180, 70, 210));
            ring.setOutlineThickness(-5.f);
            window.draw(ring);
        } else {
            const float radius = sq * 0.16f;
            sf::CircleShape dot(radius);
            dot.setFillColor(sf::Color(40, 180, 70, 180));
            dot.setPosition({layout.boardX + move.toCol * sq + sq * 0.5f - radius,
                             layout.boardY + move.toRow * sq + sq * 0.5f - radius});
            window.draw(dot);
        }
    }
}

void Renderer::drawHud(const Game& game, const Layout& layout) {
    sf::RectangleShape panel({layout.hudW, layout.windowH});
    panel.setPosition({layout.hudX, 0.f});
    panel.setFillColor(sf::Color(32, 34, 38));
    window.draw(panel);

    sf::Text title(font);
    title.setString("SHATRANJ");
    title.setCharacterSize(30);
    title.setFillColor(sf::Color(240, 217, 181));
    const auto tb = title.getLocalBounds();
    title.setPosition({layout.hudX + (layout.hudW - tb.size.x) * 0.5f, 24.f});
    window.draw(title);

    const int materialAdvantage = game.getMaterialAdvantage();

    auto drawClockCard = [&](Color side, const char* label, float y) {
        const bool active = (game.getStatus() == GameStatus::Ongoing && game.getCurrentTurn() == side);
        sf::RectangleShape card({layout.hudW - 40.f, 92.f});
        card.setPosition({layout.hudX + 20.f, y});
        card.setFillColor(side == Color::White ? sf::Color(235, 232, 224) : sf::Color(52, 54, 60));
        card.setOutlineThickness(active ? 3.f : 1.f);
        card.setOutlineColor(active ? sf::Color(70, 200, 110) : sf::Color(90, 92, 98));
        window.draw(card);

        const sf::Color textColor = (side == Color::White) ? sf::Color(25, 25, 25) : sf::Color(240, 240, 240);

        sf::Text sideLabel(font);
        sideLabel.setString(label);
        sideLabel.setCharacterSize(18);
        sideLabel.setFillColor(textColor);
        sideLabel.setPosition({layout.hudX + 34.f, y + 10.f});
        window.draw(sideLabel);

        const int sideLead = (side == Color::White) ? materialAdvantage : -materialAdvantage;
        if (sideLead > 0) {
            sf::Text leadText(font);
            leadText.setString("+" + std::to_string(sideLead));
            leadText.setCharacterSize(18);
            leadText.setFillColor(side == Color::White ? sf::Color(35, 125, 65) : sf::Color(110, 220, 140));
            const auto lb = leadText.getLocalBounds();
            leadText.setPosition({layout.hudX + layout.hudW - 34.f - lb.size.x - lb.position.x, y + 10.f});
            window.draw(leadText);
        }

        sf::Text timeText(font);
        timeText.setString(game.getClock().getFormattedTime(side));
        timeText.setCharacterSize(34);
        timeText.setFillColor(game.getClock().isFlagged(side) ? sf::Color(220, 60, 60) : textColor);
        timeText.setPosition({layout.hudX + 34.f, y + 38.f});
        window.draw(timeText);
    };

    drawClockCard(Color::Black, "BLACK", 95.f);

    sf::Text statusText(font);
    statusText.setString(game.getStatusText());
    statusText.setCharacterSize(18);
    statusText.setFillColor(sf::Color(245, 210, 120));
    const auto sb = statusText.getLocalBounds();
    statusText.setPosition({layout.hudX + (layout.hudW - sb.size.x) * 0.5f, 225.f});
    window.draw(statusText);

    drawClockCard(Color::White, "WHITE", 280.f);

    float whiteRatio = 0.5f;
    std::string evalLabel;
    if (game.getStatus() == GameStatus::Checkmate) {
        const bool whiteWon = (game.getWinner() == Color::White);
        whiteRatio = whiteWon ? 1.f : 0.f;
        evalLabel = whiteWon ? "Eval: +# (White)" : "Eval: -# (Black)";
    } else if (game.getStatus() == GameStatus::Stalemate ||
               game.getStatus() == GameStatus::InsufficientMaterial) {
        evalLabel = "Eval: 0.0";
    } else {
        const double pawns = static_cast<double>(game.getEvalCentipawns()) / 100.0;
        whiteRatio = static_cast<float>(0.5 + std::clamp(pawns, -10.0, 10.0) / 20.0);
        if (std::abs(pawns) < 0.05) {
            evalLabel = "Eval: 0.0";
        } else {
            char buf[32];
            std::snprintf(buf, sizeof(buf), "Eval: %+.1f", pawns);
            evalLabel = buf;
        }
    }

    const float barW = layout.hudW - 40.f;
    const float barX = layout.hudX + 20.f;
    const float barY = 408.f;

    sf::Text evalText(font);
    evalText.setString(evalLabel);
    evalText.setCharacterSize(18);
    evalText.setFillColor(sf::Color(225, 228, 234));
    evalText.setPosition({barX, barY});
    window.draw(evalText);

    sf::RectangleShape barBg({barW, 14.f});
    barBg.setPosition({barX, barY + 30.f});
    barBg.setFillColor(sf::Color(28, 28, 32));
    barBg.setOutlineColor(sf::Color(95, 100, 110));
    barBg.setOutlineThickness(1.5f);
    window.draw(barBg);

    sf::RectangleShape barWhite({barW * whiteRatio, 14.f});
    barWhite.setPosition({barX, barY + 30.f});
    barWhite.setFillColor(sf::Color(235, 232, 224));
    window.draw(barWhite);

    const sf::Color undoColor = game.canUndo() ? sf::Color(110, 95, 70) : sf::Color(50, 54, 62);
    const sf::Color undoText = game.canUndo() ? sf::Color::White : sf::Color(130, 134, 142);
    drawButton(getUndoButtonRect(layout), "Undo (U)", 18, undoColor, undoText);
    drawButton(getNewGameButtonRect(layout), "New Game (R)", 18, sf::Color(70, 130, 180));
}

void Renderer::drawOverlays(const Game& game, const Layout& layout) {
    if (game.isPromotionPending()) {
        static const std::array<const char*, 4> names = {"Queen", "Rook", "Bishop", "Knight"};
        for (int i = 0; i < 4; ++i) {
            drawButton(getPromotionOptionRect(layout, i),
                       names[i],
                       static_cast<unsigned int>(layout.squareSize * 0.28f),
                       sf::Color(43, 251, 167),
                       sf::Color::Black);
        }
    }

    if (game.getStatus() != GameStatus::Ongoing) {
        const float boardSize = layout.squareSize * 8.f;
        sf::RectangleShape banner({boardSize * 0.8f, layout.squareSize * 1.4f});
        banner.setPosition({layout.boardX + boardSize * 0.1f, layout.boardY + boardSize * 0.41f});
        banner.setFillColor(sf::Color(20, 20, 24, 220));
        banner.setOutlineColor(sf::Color(240, 217, 181));
        banner.setOutlineThickness(2.f);
        window.draw(banner);

        sf::Text overText(font);
        overText.setString(game.getStatusText());
        overText.setCharacterSize(static_cast<unsigned int>(layout.squareSize * 0.34f));
        overText.setFillColor(sf::Color::White);
        const auto ob = overText.getLocalBounds();
        overText.setPosition({layout.boardX + (boardSize - ob.size.x) * 0.5f,
                              banner.getPosition().y + layout.squareSize * 0.28f});
        window.draw(overText);

        sf::Text subText(font);
        subText.setString("Press R or click New Game");
        subText.setCharacterSize(static_cast<unsigned int>(layout.squareSize * 0.2f));
        subText.setFillColor(sf::Color(200, 200, 200));
        const auto subB = subText.getLocalBounds();
        subText.setPosition({layout.boardX + (boardSize - subB.size.x) * 0.5f,
                             banner.getPosition().y + layout.squareSize * 0.85f});
        window.draw(subText);
    }
}

void Renderer::draw(const Game& game) {
    window.clear(sf::Color(24, 26, 30));
    const Layout layout = computeLayout();
    if (screenMode != ScreenMode::Playing) {
        drawTimerSetup(layout);
    } else {
        drawBoardAndPieces(game, layout);
        drawHud(game, layout);
        drawOverlays(game, layout);
    }
    window.display();
}
