#pragma once
#include <string>
#include "core/grid.hpp"

class Console {
public:
    void displayGrid(Grid& grid, int iteration);
    void displayAndSave(Grid& grid, std::string& outputDir, int iteration);
};