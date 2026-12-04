#ifndef GUI_HPP
#define GUI_HPP

#include <SFML/Graphics.hpp>
#include "core/grid.hpp"

class GUI {
private:
    int cellSize;
    bool paused;
    float delay;
    bool stepRequested;
    sf::RenderWindow& window;

public:
    GUI(int cellSize, sf::RenderWindow& window);

    void displayControls() const;
    void handleEvents();
    void render(const Grid& grid);

    void togglePause();
    void setDelay(float newDelay);

    bool isPaused() const;
    float getDelay() const;
    bool isStepRequested() const;
    void clearStepFlag();
};

#endif
