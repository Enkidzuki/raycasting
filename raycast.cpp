#include "raycast.h"
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <iostream>
/*
void calculateRay(double posX, double posY, double dirX, double dirY, 
    double planeX, double planeY, int x, int screenWidth,
    int worldMap[24][24]) {

for(int x = 0; x < screenWidth; x++) {
    //calculate ray position and direction
      double cameraX = 2 * x / double(screenWidth) - 1; //x-coordinate in camera space
      double rayDirX = dirX + planeX * cameraX; //направление луча по x
      double rayDirY = dirY + planeY * cameraX; //направление луча по y
      int mapX = int(posX); 
      int mapY = int(posY); 
  
      double deltaDistX = fabs(1 / rayDirX); //расстояние до следующей точки по x для луча
      double deltaDistY = fabs(1 / rayDirY); //расстояние до следующей точки по y для луча
      int stepX = 0; //шаг по x
      int stepY = 0; //шаг по y
      double sideDistX = 0; //расстояние до стены по x
      double sideDistY = 0; //расстояние до стены по y
      bool hit = false; //true if ray hits a wall
      int side = -1; // 0 = x, 1 = y

      if (rayDirX > 0)
      {
          stepX = 1;
          sideDistX = (mapX + 1.0 - posX) * deltaDistX;
      } else
      {
          stepX = -1;
          sideDistX = (posX - mapX) * deltaDistX;
      }

      if (rayDirY > 0)
      {
        stepY = 1;
        sideDistY = (mapY + 1.0 - posY) * deltaDistY;
      } else
      {
        stepY = -1;
        sideDistY = (posY - mapY) * deltaDistY;
      }

      int steps = 0;
      while (hit == 0 && steps < 100) {
        steps++;

        if (sideDistX < sideDistY)
        {
          mapX += stepX;
          sideDistX += deltaDistX;
          side = 0;
        }
        else
        {
          mapY += stepY;
          sideDistY += deltaDistY;
          side = 1;
        }

        if (worldMap[mapX][mapY] > 0)
        {
          hit = 1;
        }
      }
    }
}
*/

Raycast::Raycast(GameMap gamemap) {
    screenWidth = 800;
    pos = sf::Vector2f(0,0);
    dir = sf::Vector2f(1,0);
    plane = sf::Vector2f(0, 0.66);
    cameraX = 0;
    x = 0;
    step.x = 0; //шаг по x
    step.x = 0; //шаг по y
    hit = false; //true if ray hits a wall
    int side = -1; // 0 = x, 1 = y
    sideDist.x = 0; // расстояние до стены по x
    sideDist.y = 0; // расстояние до стены по y
    map.x = int(pos.x); // в какой клетке находится луч
    map.y = int(pos.y); 
    deltaDist.x = fabs(1 / rayDir.x); // шаг по x для луча
    deltaDist.y = fabs(1 / rayDir.y); // шаг по y для луча
    this->gamemap = gamemap;
}

Raycast::~Raycast() = default;

void Raycast::setPlayerPos(sf::Vector2f pos) {
  this->pos = pos;
}
void Raycast::setPlayerDir(sf::Vector2f dir) {
  this->dir = dir;
}
void Raycast::setPlayerPlane(sf::Vector2f plane) {
  this->plane = plane;
}


void Raycast::dda(float cameraX) {

  hit = false;
  side = -1;

  map.x = int(pos.x);
  map.y = int(pos.y);

  rayDir.x = dir.x + plane.x * cameraX;
  rayDir.y = dir.y + plane.y * cameraX;

  deltaDist.x = fabs(1 / rayDir.x); // шаг по x для луча
  deltaDist.y = fabs(1 / rayDir.y); // шаг по y для луча


  if (rayDir.x > 0) {
      step.x = 1;
      sideDist.x = (map.x + 1.0 - pos.x) * deltaDist.x;
  } else {
      step.x = -1;
      sideDist.x = (pos.x - map.x) * deltaDist.x;
  }

  if (rayDir.y > 0) {
    step.y = 1;
    sideDist.y = (map.y + 1.0 - pos.y) * deltaDist.y;
  } else {
    step.y = -1;
    sideDist.y = (pos.y - map.y) * deltaDist.y;
  }

  int steps = 0;

  while (hit == 0 && steps < 100) {
    steps++;

    if (sideDist.x < sideDist.y)
    {
      map.x += step.x;
      sideDist.x += deltaDist.x;
      side = 0;
    }
    else
    {
      map.y += step.y;
      sideDist.y += deltaDist.y;
      side = 1;
    }

    if ((gamemap.worldMap[int(map.x)][int(map.y)]) > 0)
    {
      hit = 1;

      if (side == 0) {
        rayLength = sideDist.x - deltaDist.x;
      } else {
        rayLength = sideDist.y - deltaDist.y;
      }

      hitmap[int(map.x)][int(map.y)] = gamemap.worldMap[int(map.x)][int(map.y)];

      endPoint.x = pos.x + rayDir.x * rayLength;
      endPoint.y = pos.y + rayDir.y * rayLength;
      
      endpoints.push_back(endPoint);
    }


  }
}

void Raycast::raycasting() {

  endpoints.clear();

  for (int i = 0; i < 24; i++) {
    for (int j = 0; j < 24; j++) {
        hitmap[i][j] = false;
    }
}

  for (int x = 0; x < screenWidth; x++) {
    float cameraX = 2 * x / double(screenWidth) - 1;
    dda(cameraX);  // передаёшь cameraX внутрь
}
}