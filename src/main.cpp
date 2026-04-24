#define SDL_MAIN_HANDLED
#include "core/Game.hpp"

int main() {
    Game game;

    if (!game.initialize("Tower Defense - Step 1", 1280, 720)) {
        return 1;
    }

    game.run();
    return 0;
}
