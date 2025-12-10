#ifndef GRID_H
#define GRID_H

#include <vector>
#include <random>

#include <SFML/Graphics.hpp> // more on: https://www.sfml-dev.org/

#include "cell.h"


class Grid{
    private:
        int m_rows;
        int m_cols;
        int m_cellSize;
        // More on this approach of 1D Vector, TODO: write about this that ive learned
        std::vector<Cell> m_currentCells;
        std::vector<Cell> m_nextCells; 
        
        public:
        Grid(int rows, int cols, int cellSize);
        
        // randomizer - Mersenne Twister
        std::mt19937 m_mersenneTwister;
        std::uniform_int_distribution<int> m_die6;

        // game state functions
        void reset();
        void randomize();

        void update(); // game loop

        void draw(sf::RenderWindow& window);
        void setInput(int x, int y);

        // getters
        int getCellSize() const;
        const std::vector<Cell>& getCurrentCells() const;
        const std::vector<Cell>& getNextCells() const;

    private: 
        // receives the row and col index of the cell 
        int counterNeighbours(int row, int col); 

};

#endif