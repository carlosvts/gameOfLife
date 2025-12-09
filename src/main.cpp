#include <SFML/Graphics.hpp>
#include <iostream>

#include "cell.h"
#include "grid.h"

constexpr int CELL_SIZE = 10;
constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 800;


int main() {
    Grid grid(WINDOW_HEIGHT/CELL_SIZE, WINDOW_WIDTH/CELL_SIZE, CELL_SIZE);
    
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Carlos (linus)' Game Of Life");
    window.setFramerateLimit(60);
    
    sf::Clock clock;
    bool isRunning = false;

    // game loop
    while (window.isOpen()){
        sf::Event event;
        while(window.pollEvent(event)){
            if(event.type == sf::Event::Closed) { window.close(); }
            if(event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                int x = event.mouseButton.x;
                int y = event.mouseButton.y;
                std::cout << "X: " << x << " Y: " << y << std::endl;
                grid.setInput(x, y);
            }
            if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) { isRunning = !isRunning; }
        }

        clock.getElapsedTime().asMilliseconds();
        if (isRunning && clock.getElapsedTime().asMilliseconds() >= 300){
            grid.update();
            clock.restart();
        }
        window.clear();
        grid.draw(window);
        window.display();
    }
    
    return EXIT_SUCCESS;
}