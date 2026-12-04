#include "console/console.hpp"
#include "console/file_manager.hpp"
#include <iostream>

void Console::displayGrid(const Grid& grid, int iteration) {
    std::cout << "Iteration : " << iteration << std::endl;
    for (int i = 0; i < grid.getRows(); i++) {
        for (int j = 0; j < grid.getCols(); j++) {
            std::cout << (grid.getCell(i, j).isAlive() ? "1" : "0") << (j + 1 < grid.getCols() ? " " : "");
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

void Console::displayAndSave(const Grid& grid, const std::string& outputDir, int iteration) {
    displayGrid(grid, iteration);
    FileManager::saveGrid(grid, outputDir, iteration);
}
