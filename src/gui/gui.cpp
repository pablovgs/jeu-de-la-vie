#include "gui/gui.hpp"
#include <iostream>

GUI::GUI(int cellSize, sf::RenderWindow& window)
    : cellSize(cellSize),
      paused(false),
      delay(0.2f),
      stepRequested(false),
      window(window) {}

void GUI::displayControls() const {
    std::cout << "=== Controles ===" << std::endl;
    std::cout << "  Espace      : Pause / Reprendre" << std::endl;
    std::cout << "  Haut / +    : Accelerer" << std::endl;
    std::cout << "  Bas / -     : Ralentir" << std::endl;
    std::cout << "  Droite / N  : Generation suivante (manuel)" << std::endl;
    std::cout << "  Echap       : Quitter" << std::endl;
}

void GUI::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        } else if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                window.close();
            } else if (event.key.code == sf::Keyboard::Space) {
                togglePause();
            } else if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::Add) {
                setDelay(delay - 0.05f);
            } else if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::Subtract) {
                setDelay(delay + 0.05f);
            } else if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::N) {
                stepRequested = true;
            }
        }
    }
}

void GUI::render(const Grid& grid) {
    window.clear(sf::Color(30, 30, 30));

    float size = static_cast<float>(cellSize) - 1.0f;
    if (size < 1.0f) {
        size = 1.0f;
    }

    sf::RectangleShape cellShape(sf::Vector2f(size, size));
    cellShape.setFillColor(sf::Color::White);

    for (int r = 0; r < grid.getRows(); ++r) {
        for (int c = 0; c < grid.getCols(); ++c) {
            if (grid.getCell(r, c).isAlive()) {
                cellShape.setPosition(
                    static_cast<float>(c * cellSize),
                    static_cast<float>(r * cellSize)
                );
                window.draw(cellShape);
            }
        }
    }

    window.display();
}

void GUI::togglePause() {
    paused = !paused;
}

void GUI::setDelay(float newDelay) {
    if (newDelay < 0.02f) {
        delay = 0.02f;
    } else if (newDelay > 2.0f) {
        delay = 2.0f;
    } else {
        delay = newDelay;
    }
}

bool GUI::isPaused() const {
    return paused;
}

float GUI::getDelay() const {
    return delay;
}

bool GUI::isStepRequested() const {
    return stepRequested;
}

void GUI::clearStepFlag() {
    stepRequested = false;
}
