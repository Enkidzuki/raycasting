#include "game.h"
#include "raycast.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Vertex.hpp>
#include <iostream>

// private functions

void Game::initVariables() {
    this->window = nullptr;
    gridHeight = float(600) / 24;
    gridOffset = (float(800) / 24 - gridHeight) / 2 * gridHeight;
    playerDir = sf::Vector2f(1,0);
    playerPlane = sf::Vector2f(0,0.66);
}

void Game::initWindow() {
    this->window = new sf::RenderWindow(sf::VideoMode({800, 600}), "main");
    this->window->setFramerateLimit(60);
}

void Game::initObjects() {
    this->player.setPosition(sf::Vector2f(400 - 25, 500 - 25));
    this->player.setRadius(gridHeight/2);
    this->player.setFillColor(sf::Color::Green);
    this->player.setOutlineColor(sf::Color::White);
    this->player.setOutlineThickness(1.f);
}

// costructor

Game::Game(){
    this->initVariables();
    this->createMap();
    this->initObjects();
    this->initWindow();
}

Game::~Game() {
    delete this->window;
}

// accessors
bool Game::windowIsOpen() {
    return this->window->isOpen();
}

sf::Vector2f Game::getPlayerPosition() const {
    return this->player.getPosition();
}



sf::Vector2f Game::getPlayerCenter() const {
    const float radius = this->player.getRadius();
    return this->player.getPosition() + sf::Vector2f(radius, radius);
}


// functions
void Game::createMap() {

    for (int i = 0; i < 24; i++) {
        for (int y = 0; y < 24; y++) {
            sf::RectangleShape grid;
            grid.setSize(sf::Vector2f(gridHeight, gridHeight));
            grid.setFillColor(sf::Color::White);
            grid.setOutlineColor(sf::Color::Black);
            grid.setOutlineThickness(1.f);
            grid.setPosition(sf::Vector2f(y * gridHeight + gridOffset, i * gridHeight));
            gridMap[y][i] = grid;
        }
    }
}

void Game::pollEvent() {

    // Обработка событий (закрытие окна)
    while (const std::optional event = this->window->pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window->close();
    }
}

void Game::update() {

    this->pollEvent();
}

void Game::raycasting(Raycast& raycast) {
    raycast.setPlayerPos(sf::Vector2f((getPlayerCenter().x - gridOffset) / gridHeight, getPlayerCenter().y / gridHeight));
    raycast.setPlayerDir(playerDir);
    raycast.setPlayerPlane(playerPlane);
    raycast.raycasting();

    std::cout << (getPlayerCenter().x - gridOffset) / gridHeight << "   " << getPlayerCenter().y / gridHeight << "\n";
    //std::cout << "Number of rays: " << raycast.endpoints.size() << std::endl;

    auto center = getPlayerCenter();
    for (const auto& ray : raycast.endpoints) {

        //std::cout << ray.x << " " << ray.y << "\n";

        sf::Vertex line[] = {
            sf::Vertex{sf::Vector2f(center.x, center.y), sf::Color::Red},
            sf::Vertex{sf::Vector2f(ray.x * gridHeight + gridOffset, ray.y * gridHeight), sf::Color::Red}
        };

        //std::cout << ray.x * gridHeight + gridOffset << " " << ray.y * gridHeight << "\n";

        this->window->draw(line, 2, sf::PrimitiveType::Lines);
    }
}

void Game::handleInput(float deltaTime) {
    float moveSpeed = 60.0f * deltaTime;   // скорость движения (3 клетки в секунду)
    float rotSpeed = 2.0f * deltaTime;    // скорость поворота (2 радиана в секунду)
    
    // --- ПОВОРОТ (A и D) ---
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        // Поворот влево
        float oldDirX = playerDir.x;
        playerDir.x = playerDir.x * cos(rotSpeed) - playerDir.y * sin(rotSpeed);
        playerDir.y = oldDirX * sin(rotSpeed) + playerDir.y * cos(rotSpeed);
        
        float oldPlaneX = playerPlane.x;
        playerPlane.x = playerPlane.x * cos(rotSpeed) - playerPlane.y * sin(rotSpeed);
        playerPlane.y = oldPlaneX * sin(rotSpeed) + playerPlane.y * cos(rotSpeed);
    }
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        // Поворот вправо
        float oldDirX = playerDir.x;
        playerDir.x = playerDir.x * cos(-rotSpeed) - playerDir.y * sin(-rotSpeed);
        playerDir.y = oldDirX * sin(-rotSpeed) + playerDir.y * cos(-rotSpeed);
        
        float oldPlaneX = playerPlane.x;
        playerPlane.x = playerPlane.x * cos(-rotSpeed) - playerPlane.y * sin(-rotSpeed);
        playerPlane.y = oldPlaneX * sin(-rotSpeed) + playerPlane.y * cos(-rotSpeed);
    }
    
    // --- ДВИЖЕНИЕ ВПЕРЁД/НАЗАД (W и S) ---
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        // Движение вперёд по направлению взгляда
        float newX = getPlayerPosition().x + playerDir.x * moveSpeed;
        float newY = getPlayerPosition().y + playerDir.y * moveSpeed;
   /*     
        // Проверка столкновений (опционально)
        if (worldMap[int(newX)][int(playerPos.y)] == 0)
            playerPos.x = newX;
        if (worldMap[int(playerPos.x)][int(newY)] == 0)
            playerPos.y = newY;
    */
        player.setPosition(sf::Vector2f(newX, newY));

    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        // Движение назад (против направления)
        float newX = getPlayerPosition().x - playerDir.x * moveSpeed;
        float newY = getPlayerPosition().y - playerDir.y * moveSpeed;
    /*
        if (worldMap[int(newX)][int(playerPos.y)] == 0)
            playerPos.x = newX;
        if (worldMap[int(playerPos.x)][int(newY)] == 0)
            playerPos.y = newY;
    */
        player.setPosition(sf::Vector2f(newX, newY));
    }
}

void Game::render(Raycast& raycast) {

     // Заливаем фон черным цветом
     this->window->clear(sf::Color::White);

    // draw objects

    for (int i = 0; i < 24; i++) {
        for (int y = 0; y < 24; y++) {
            if (raycast.hitmap[i][y] > 0) {
                this->gridMap[i][y].setFillColor(sf::Color::Blue);
            } else {
                this->gridMap[i][y].setFillColor(sf::Color::White);
            }
            this->window->draw(gridMap[i][y]);
        }
    }
    
    this->raycasting(raycast);

    this->window->draw(this->player);

     // Отображаем все, что нарисовано, на экране
     this->window->display();
}