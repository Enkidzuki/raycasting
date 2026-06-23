#ifndef GAME_H
#define GAME_H

#include "raycast.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>

// Game engine

class Game {

private:

// variables
sf::RenderWindow* window;
sf::VideoMode videoMode;
float gridHeight;
float gridOffset;
sf::RectangleShape gridMap[24][24];
sf::Vector2f playerDir;
sf::Vector2f playerPlane;

// game objects
sf::CircleShape player;

// private fuctions
void initVariables();
void initWindow();
void initObjects();

public:
// construtor / destructor
    Game();
    ~Game();

// functions
    void createMap();
    void update();
    void render(Raycast& raycast);
    void pollEvent();
    void raycasting(Raycast& raycast);
    void handleInput(float deltaTime);

// accessors
bool windowIsOpen();
sf::Vector2f getPlayerPosition() const;
sf::Vector2f getPlayerCenter() const;

};
#endif