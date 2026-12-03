#include "logic/Game.hpp"

int main()
{
    Game game{0.1f, 25.f, 0.f, 0.f, Config::HEADLESS, Config::WORLD_WIDTH};
    game.run();

    return 0;
}
