#include <iostream>
#include <random>

#include "grid.h"

Grid::Grid(int rows, int cols, int cellSize)
    : m_rows(rows),
    m_cols(cols),
    m_cellSize(cellSize),
    // randomizer - Mersenne Twister
    m_mersenneTwister(std::random_device{}()),  
    m_die6(1, 8) // emulates a dice with 8 sides
{
    // 1d pseudo'2d' array
    m_currentCells.resize(m_rows * cols);
    m_nextCells.resize(m_rows * cols);
}

void Grid::draw(sf::RenderWindow& window){
    sf::RectangleShape cell;
    cell.setSize(sf::Vector2(static_cast<float>(getCellSize() - 1), static_cast<float>(getCellSize() - 1)));
                        // manter assim ou fazer rows * cols?
    for(int i = 0; i < m_currentCells.size(); ++i) {
        if (!m_currentCells.at(i).isAlive) { continue; }
        // get position (TODO: explained later )
        int pixelCol, pixelRow;
        pixelCol = (i % m_cols) * getCellSize();
        pixelRow = (i / m_cols) * getCellSize();
        
        cell.setPosition(pixelCol, pixelRow);
        
        // color
        sf::Color color; 
        switch (m_currentCells.at(i).age){
            case 0:
                color = sf::Color::White;
                break;
            case 1:
                color = sf::Color::Cyan;
                break;
            case 2:
                color = sf::Color::Green;
                break;
            case 3:
                color = sf::Color::Red;
                break;
            case 4:
                color = sf::Color::Yellow;
            case 5:
                color = sf::Color::Blue;
            default:
                color = sf::Color::Magenta;
                break;
        };
        cell.setFillColor(color);
        window.draw(cell);
    }
}

// Sets a cell to be dead or alive based on user input
// x and y are pixel coord
void Grid::setInput(int x, int y) {
    int colPosX = x/getCellSize();
    int colPosY = y/getCellSize();
    int index = colPosY * m_cols + colPosX;
    std::cout << "Convertido para Grid -> Col: " << colPosX << " Row: " << colPosY << std::endl;
    
    // changes the death/alive status (like a toggle)
    m_currentCells.at(index).isAlive = !m_currentCells.at(index).isAlive;
}

// Updates game state
void Grid::update(){
    // reads from currentCells, update nextCells
    for(int i = 0; i < m_currentCells.size(); ++i){
        int row =  (i / m_cols);
        int col =  (i % m_cols);
        int aliveNeighbours = counterNeighbours(row, col);
        if (m_currentCells.at(i).isAlive){
            if(aliveNeighbours < 2) { m_nextCells.at(i).isAlive = false; m_nextCells.at(i).age = 0; }
            else if(aliveNeighbours > 3) { m_nextCells.at(i).isAlive = false; m_nextCells.at(i).age = 0; }
            else { 
                m_nextCells.at(i).isAlive = true; 
                m_nextCells.at(i).age = m_currentCells.at(i).age + 1;
            }
        }
        // is dead
        else {
            if(aliveNeighbours == 3) {
                m_nextCells.at(i).isAlive = true;
                m_nextCells.at(i).age = 1;
                continue;
            }
            m_nextCells.at(i).isAlive = false;
            m_nextCells.at(i).age = 0;
        }
    }
    m_currentCells.swap(m_nextCells);
}

int Grid::counterNeighbours(int row, int col){
    int aliveNeighbours {};
    for(int i = -1; i <= 1; ++i){
        for(int j = -1; j <= 1; ++j){
            int neighborRow = row + i;
            int neighborCol = col + j;

            // check to not go out of bounds
            if((neighborRow < 0 || neighborRow > m_rows - 1 ) || ((neighborCol < 0 || neighborCol > m_cols - 1))) { continue; }

            // check to not count itself
            if(neighborRow == row && neighborCol == col) { continue; }

            int neighborIndex = (neighborRow * m_cols) + neighborCol;
            if (m_currentCells.at(neighborIndex).isAlive) { ++aliveNeighbours; }
        }
    }
    return aliveNeighbours;
}

void Grid::reset() {
    for(int i = 0; i < m_currentCells.size(); ++i) {
        m_currentCells.at(i).isAlive = false;
        m_currentCells.at(i).age = 0;
    }
}

void Grid::randomize() {
    for (int i = 0; i < m_currentCells.size(); ++i) {
        // Since the possibilities are from 1 up to 8
        // choose between 1 or 2 is aprox 25% of cells on the screen
        if (m_die6(m_mersenneTwister) <= 2){
            m_currentCells.at(i).isAlive = true;
            m_currentCells.at(i).age = 0;
        }
    }
}


// Getters
int Grid::getCellSize() const { return m_cellSize; }
const std::vector<Cell>& Grid::getCurrentCells() const { return m_currentCells; }
const std::vector<Cell>& Grid::getNextCells() const { return m_nextCells; }