#ifndef RAYCAST_H
#define RAYCAST_H
#include <SFML/System/Vector2.hpp>
#include <vector>
#include "gamemap.h"


class Raycast {
private:

// variables    
    sf::Vector2f pos; // позиция игрока
    sf::Vector2f dir; // вектор направления игрока
    sf::Vector2f rayDir; // вектор направления луча
    sf::Vector2f map; // в какой клетке находится луч
    sf::Vector2f deltaDist; // шаг луча до клетки по x и y. 
    sf::Vector2f sideDist; // расстояние до следующей стены от игрока (sideDist.x += sideDist.y)
    sf::Vector2f step; // вектор движения
    sf::Vector2f plane; // FOV
    GameMap gamemap;
    sf::Vector2f endPoint;
    void dda(float cameraX);
    
    int side; // 0 = x, 1 = y
    bool hit;
    float cameraX; // от левого края экрана (-1) до правого (1)
    int x;
    int screenWidth;
    float rayLength;

// private functions


public:

    // constructor / destructor
    Raycast(GameMap gamemap);
    ~Raycast();

    std::vector<sf::Vector2f> endpoints;
    int hitmap[24][24];

    // public functions
    void raycasting();
    void setPlayerPos(sf::Vector2f pos);
    void setPlayerDir(sf::Vector2f dir);
    void setPlayerPlane(sf::Vector2f plane);

};

#endif