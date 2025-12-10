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
    
    sf::Font font;
    if (!font.loadFromFile("UniverseCondensed.ttf")) { 
        return EXIT_FAILURE; 
    }
    sf::Text pauseText;
    pauseText.setFont(font);
    pauseText.setString("Paused");
    pauseText.setPosition(30.f, 30.f);
    pauseText.setCharacterSize(30);
    pauseText.setFillColor(sf::Color::Red);

    sf::Text commandsHelperText;
    commandsHelperText.setFont(font);
    commandsHelperText.setString("Space - Pause\nQ - Randomize\nR - Resets");
    commandsHelperText.setPosition(WINDOW_WIDTH - 120.f, 30.f);
    commandsHelperText.setCharacterSize(20);
    commandsHelperText.setFillColor(sf::Color::White);

    sf::Text title;
    title.setFont(font);
    title.setString("Carlos's Game Of Life");

    // Via: https://learnsfml.com/basics/graphics/how-to-center-text/
    title.setPosition((WINDOW_WIDTH - title.getLocalBounds().width) / 2, 30.f);
    title.setCharacterSize(24);
    title.setFillColor(sf::Color::White);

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
            // === COMMANDS ===
            // pause
            if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) { isRunning = !isRunning; }
            // reset
            if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R) { grid.reset();}
            // random
            if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Q) { grid.randomize(); }
        }

        clock.getElapsedTime().asMilliseconds();
        if (isRunning && clock.getElapsedTime().asMilliseconds() >= 300){
            grid.update();
            clock.restart();
        }
                
        window.clear();
        grid.draw(window);
        window.draw(commandsHelperText);
        window.draw(title);
        
        if (!isRunning) {
            window.draw(pauseText);
        }
        
        window.display();
    }
    
    return EXIT_SUCCESS;
}