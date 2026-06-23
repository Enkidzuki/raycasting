# raycasting

Raycasting engine in C++ with SFML — a Wolfenstein 3D style 3D renderer.

## Features

- 2D map with wall detection
- Raycasting with DDA algorithm
- Player movement (WASD) and rotation (A/D)
- Visual ray display on 2D map
- Hitmap visualization (walls hit by rays are highlighted)

## Technologies

- C++
- SFML (graphics, window, system)
- CMake

## How to build

### Linux (Arch, Ubuntu, etc.)

```bash
sudo pacman -S sfml cmake gcc  # Arch Linux
# or
sudo apt install libsfml-dev cmake g++  # Ubuntu/Debian

mkdir build
cd build
cmake ..
make
./Raycaster
