#include "tests/tests.hpp"
#include "core/conway_rule.hpp"
#include "core/grid.hpp"
#include "console/file_manager.hpp"

#include <iostream>
#include <utility>

bool Tests::verifyGridAfterIterations(
    const std::string& inputPath,
    const std::string& expectedPath,
    int iterations
) {
    ConwayRule rule;
    Grid currentGrid = FileManager::loadGrid(inputPath, &rule);
    Grid nextGrid(currentGrid.getRows(), currentGrid.getCols(), &rule);

    for (int i = 0; i < iterations; ++i) {
        currentGrid.computeNextGeneration(nextGrid);
        std::swap(currentGrid, nextGrid);
    }

    Grid expectedGrid = FileManager::loadGrid(expectedPath, &rule);
    return currentGrid.isEqual(expectedGrid);
}

bool Tests::testConwayRule() {
    ConwayRule rule;
    bool ok = true;
    ok = ok && !rule.computeNextState(true, 1);
    ok = ok && rule.computeNextState(true, 2);
    ok = ok && rule.computeNextState(true, 3);
    ok = ok && !rule.computeNextState(true, 4);
    ok = ok && !rule.computeNextState(false, 2);
    ok = ok && rule.computeNextState(false, 3);
    ok = ok && !rule.computeNextState(false, 4);
    return ok;
}

bool Tests::testCountNeighbors() {
    ConwayRule rule;
    Grid grid(3, 3, &rule);
    grid.setCellState(0, 1, true);
    grid.setCellState(1, 0, true);
    grid.setCellState(1, 2, true);
    return grid.countAliveNeighbors(1, 1) == 3 && grid.countAliveNeighbors(0, 0) == 2;
}

int Tests::runAllTests() {
    int passed = 0;
    int total = 0;

    auto report = [&](const std::string& name, bool result) {
        ++total;
        if (result) {
            ++passed;
            std::cout << "[PASS] " << name << std::endl;
        } else {
            std::cout << "[FAIL] " << name << std::endl;
        }
    };

    report("ConwayRule transitions", testConwayRule());
    report("Grid::countAliveNeighbors", testCountNeighbors());
    report("Block stability (5 iterations)",
           verifyGridAfterIterations("grids/block.txt", "grids/block.txt", 5));
    report("Blinker oscillator (1 iteration)",
           verifyGridAfterIterations("grids/blinker.txt", "grids/blinker_iter1.txt", 1));
    report("Blinker oscillator (2 iterations)",
           verifyGridAfterIterations("grids/blinker.txt", "grids/blinker.txt", 2));
    report("Glider movement (4 iterations)",
           verifyGridAfterIterations("grids/glider.txt", "grids/glider_iter4.txt", 4));

    std::cout << "\nResult: " << passed << "/" << total << " tests passed." << std::endl;
    return (passed == total) ? 0 : 1;
}

int main() {
    return Tests::runAllTests();
}
