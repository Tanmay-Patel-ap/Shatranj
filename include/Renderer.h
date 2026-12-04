#pragma once

#include "Game.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>

class Renderer {
private:
    enum class ScreenMode {
        TimerPresets,
        CustomTimer,
        Playing
    };

    struct Layout {
        float boardX;
        float boardY;
        float squareSize;
        float hudX;
        float hudW;
        float windowW;
        float windowH;
    };

    sf::RenderWindow window;
    sf::Font font;
    std::unordered_map<char, sf::Texture> textures;
    ScreenMode screenMode;
    int customWhiteMin;
    int customBlackMin;
    int customIncSec;

    void loadAssets();
    Layout computeLayout() const;

    sf::FloatRect getUndoButtonRect(const Layout& layout) const;
    sf::FloatRect getNewGameButtonRect(const Layout& layout) const;
    sf::FloatRect getPromotionOptionRect(const Layout& layout, int index) const;
    sf::FloatRect getPresetRect(const Layout& layout, int index) const;
    sf::FloatRect getCustomButtonRect(const Layout& layout) const;
    sf::FloatRect getStepperButtonRect(const Layout& layout, int row, bool isPlus) const;
    sf::FloatRect getCustomActionRect(const Layout& layout, int index) const;

    void drawButton(const sf::FloatRect& rect,
                    const std::string& label,
                    unsigned int fontSize,
                    const sf::Color& fillColor,
                    const sf::Color& textColor = sf::Color::White);

    void handleMouseClick(Game& game, int mouseX, int mouseY);
    void handleSetupClick(Game& game, const sf::Vector2f& pos, const Layout& layout);
    void drawTimerSetup(const Layout& layout);
    void drawBoardAndPieces(const Game& game, const Layout& layout);
    void drawHud(const Game& game, const Layout& layout);
    void drawOverlays(const Game& game, const Layout& layout);

public:
    Renderer();

    bool isOpen() const { return window.isOpen(); }
    bool isSetupOpen() const { return screenMode != ScreenMode::Playing; }
    void processEvents(Game& game);
    void draw(const Game& game);
};
