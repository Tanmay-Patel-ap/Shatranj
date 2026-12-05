#include "Game.h"
#include "Renderer.h"

int main() {
    Game game(5, 2);
    Renderer renderer;

    while (renderer.isOpen()) {
        renderer.processEvents(game);
        if (!renderer.isSetupOpen()) {
            game.update();
        }
        renderer.draw(game);
    }

    return 0;
}
