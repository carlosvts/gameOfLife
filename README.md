# Conway's Game of Life (C++ & SFML)

![C++](https://img.shields.io/badge/c++-%2300599C.svg?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![SFML](https://img.shields.io/badge/SFML-8CC445?style=for-the-badge&logo=sfml&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)

A high-performance Cellular Automaton simulator built with modern C++ and rendered using SFML.

![Game Demo](path/to/your/glider_gif.gif)
*(TODO)*

## About the Project

This project is an implementation of Conway's Game of Life. The primary goal was to explore memory optimization concepts, OOP, simulation logic, and graphics rendering.

This project utilizes a 1d vector (`std::vector`) to represent a 2 dimensional vector. Using a technique called Row-Major Order

## Features

* Classic cellular automaton following Conway's 4 rules.
* Utilizes the **Mersenne Twister (`std::mt19937`)** engine for generating random initial states based on a Mersenne prime.
* **Interactive Controls:**
    * Pause/Resume simulation.
    * Clear or Randomize the grid.
    * Draw/Kill cells using the mouse.
* **Visual Feedback:** Cells change color based on their survival age.
* Applies a Convolution Kernel technique to the Moore Neighborhood.

## Controls

| Key / Action | Function |
| :--- | :--- |
| **Left Click** | Draw/Toggle cell state |
| **Space** | Pause / Resume Simulation |
| **R** | Reset grid |
| **Q** | Randomize grid |
| **C** | Clear grid (Reset) |

## How to Build and Run

This project was developed in a Linux environment (Fedora) and includes a **Makefile** for automated building.

### Prerequisites

You need a C++ compiler (`g++`) and the `SFML` library installed.

* **Fedora:** `sudo dnf install SFML-devel gcc-c++ make`
* **Arch:** `sudo pacman -S sfml base-devel`
* **Debian/Ubuntu:** `sudo apt install libsfml-dev g++ make`

### Building

1.  Clone the repository:
    ```bash
    git clone https://github.com/carlosvts/GameOfLife
    cd GameOfLife
    ```

2.  Compile using Make:
    ```bash
    make
    ```

3.  Run the application:
    ```bash
    ./gameoflife
    ```
