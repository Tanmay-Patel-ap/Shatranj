#pragma once

#include "Game.h"
#include <SFML/Graphics.hpp>
#include <unordered_map>

class Renderer {
private:
    enum class ScreenMode {
        ModeSelect,
        MatchSetup,
        TimerPresets,
        CustomTimer,
        Playing
    };

    sf::RenderWindow window;
    sf::Font font;
    std::unordered_map<char, sf::Texture> textures;
    ScreenMode screenMode;
    MatchConfig draftConfig;

    void loadAssets();
    void handleMouseClick(Game& game, int mouseX, int mouseY);
    void drawSetupScreen(float w, float h);
    void drawGameScreen(const Game& game, float w, float h);

public:
    Renderer();

    bool isOpen() const { return window.isOpen(); }
    bool isSetupOpen() const { return screenMode != ScreenMode::Playing; }
    void processEvents(Game& game);
    void draw(const Game& game);
};
