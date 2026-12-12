# Relativistic-Black-Hole-Raytracer
Real-time 3D gravitational lensing and accretion disk simulation in C++ using OpenMP and SFML 3.
# Relativistic Black Hole Ray-Tracer

A real-time 3D gravitational lensing and accretion disk simulation written in **C++** using **OpenMP** and **SFML 3**.

## Features
* **Relativistic Ray-Marching:** Numerically integrates photon trajectories in curved spacetime using General Relativity corrections ($\frac{3GML^2}{c^2 r^4}$) and Schwarzschild event horizon detection ($r_s = \frac{2GM}{c^2}$).
* **Multi-Core Rendering:** Uses OpenMP (`#pragma omp parallel for`) across CPU threads to achieve 60 FPS at `800 x 600` resolution.
* **Custom Math & Rendering:** Built from scratch with custom 3D vector math and direct RGBA pixel-buffer updates (`sf::Texture::update`).

## Build & Run (Windows)
Requires a C++17 compiler (e.g., MinGW-w64) with OpenMP support and **SFML 3** (static linking):

```bash
g++ -O3 -std=c++17 -fopenmp main.cpp -o blackhole.exe -DSFML_STATIC -lsfml-graphics-s -lsfml-window-s -lsfml-system-s -lopengl32 -lwinmm -lgdi32
blackhole.exe
