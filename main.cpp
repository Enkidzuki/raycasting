#include "game.h"
#include "gamemap.h"
#include "raycast.h"
#include <SFML/System/Clock.hpp>
#include <iostream>

int main()
{
    Game game;
    GameMap gamemap;
    Raycast raycast(gamemap);

    sf::Clock clock;
    
    // Главный игровой цикл
    while (game.windowIsOpen())
    {
        float deltaTime = clock.restart().asSeconds();  // SFML Clock
        std::cout << "deltaTime: " << deltaTime << std::endl;  // ← должно быть ~0.016
        game.handleInput(deltaTime);
        game.update();
        game.render(raycast);
    }

    return 0;
}