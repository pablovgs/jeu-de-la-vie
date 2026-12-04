#pragma once
#include <string>
#include "core/grid.hpp"

class Console {
public:
    void displayGrid(const Grid& grid, int iteration);
    void displayAndSave(const Grid& grid, const std::string& outputDir, int iteration);
};
