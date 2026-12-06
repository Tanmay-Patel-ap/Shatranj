#include "Game.h"
#include "Renderer.h"

int main() {
    Game game;
    Renderer renderer;

    while (renderer.isOpen()) {
        renderer.processEvents(game);
        if (!renderer.isSetupOpen()) {
            game.update();
        }
        renderer.draw(game);
        if (!renderer.isSetupOpen() && game.isBotTurn()) {
            game.playBotMove();
        }
    }

    return 0;
}
