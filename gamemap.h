#ifndef GAMEMAP_H
#define GAMEMAP_H
#include <SFML/System/Vector2.hpp>


class GameMap {
public:
    GameMap();
    ~GameMap();
    sf::Vector2f startPos;
    sf::Vector2f startDir;
    int worldMap[24][24];
    // int checkWall(int x, int y);

};

#endif