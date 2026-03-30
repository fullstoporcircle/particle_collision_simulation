<<<<<<< HEAD
# 2D Particle Collision Simulation

A real-time particle system written in C++17 with SFML, featuring elastic collisions between particles and boundaries.

## Features
- 150+ particles with random radii, masses, and colors
- Realistic collision response (momentum conservation + coefficient of restitution)
- Real-time rendering at 60+ FPS on integrated graphics
- Boundary collision handling

## Demo
[Watch the demo video](https://youtu.be/你的视频ID)

## How to Build & Run
### Prerequisites
- SFML 2.6+
- C++17 compiler (Visual Studio 2022 or MinGW)

### Build (Visual Studio)
1. Clone the repo.
2. Configure SFML include/lib paths in project properties.
3. Copy SFML DLLs to output directory.
4. Build and run.

### Build (MinGW)
```bash
g++ -std=c++17 main.cpp -o particle -I/path/to/sfml/include -L/path/to/sfml/lib -lsfml-graphics -lsfml-window -lsfml-system
=======