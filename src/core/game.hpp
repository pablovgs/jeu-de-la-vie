#pragma once
#include <string>
#include "core/grid.hpp"
#include "core/conway_rule.hpp"

class Game {
public:
    Game(int argc, char* argv[]);
    void run();

private:
    ConwayRule rule;
    Grid currentGrid;
    std::string filePath;
    bool toric = false;

    void askFile(int argc, char* argv[]);
    int askMode() const;
    void runConsole();
    void runGraphic();
};