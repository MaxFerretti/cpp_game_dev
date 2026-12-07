#include <iostream>
#include "raylib.h"
#include "Game.hpp"

int main()
{
    Game game;

    while (!game.ShouldClose())
    {
        // Update game logic
        game.Update(GetFrameTime());
        game.Draw();
    }

    return 0;
}

