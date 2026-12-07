#include "game.h"

#include <exception>
#include <iostream>

int main()
{
    try
    {
        Game game;
        game.startGame();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Console Snake could not start: "
                  << error.what() << std::endl;
        return 1;
    }

    return 0;
}
