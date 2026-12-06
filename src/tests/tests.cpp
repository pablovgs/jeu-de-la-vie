#include "tests/tests.hpp"
#include "core/conway_rule.hpp"
#include "core/grid.hpp"
#include "console/file_manager.hpp"

#include <iostream>
#include <utility>

bool Tests::verifyGridAfterIterations(
    const std::string& inputPath,
    const std::string& expectedPath,
    int iterations,
    bool toric
) {
    ConwayRule rule;
    Grid currentGrid = FileManager::loadGrid(inputPath, &rule);
    Grid nextGrid(currentGrid.getRows(), currentGrid.getCols(), &rule);
    currentGrid.setToric(toric);
    nextGrid.setToric(toric);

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

bool Tests::testCountNeighborsToric() {
    ConwayRule rule;
    Grid grid(3, 3, &rule, true);
    grid.setCellState(0,1,true);
    grid.setCellState(1,0,true);
    grid.setCellState(1,2,true);
    return grid.countAliveNeighbors(1,1) == 3 && grid.countAliveNeighbors(0,0) == 3;
}

int Tests::runAllTests() {
    int passed = 0;
    int total = 0;

    auto report = [&](const std::string& name, bool result) {
        ++total;
        if (result) {
            ++passed;
            std::cout << "[OK]    " << name << std::endl;
        } else {
            std::cout << "[ECHEC] " << name << std::endl;
        }
    };

    report("Transitions ConwayRule", testConwayRule());
    report("Comptage des voisins (Grid::countAliveNeighbors)", testCountNeighbors());
    report("Comptage des voisins en mode torique", testCountNeighborsToric());
    report("Stabilite du bloc (5 iterations)",
           verifyGridAfterIterations("grids/block.txt", "grids/block.txt", 5));
    report("Oscillateur blinker (1 iteration)",
           verifyGridAfterIterations("grids/blinker.txt", "grids/blinker_iter1.txt", 1));
    report("Oscillateur blinker (2 iterations)",
           verifyGridAfterIterations("grids/blinker.txt", "grids/blinker.txt", 2));
    report("Deplacement du planeur (4 iterations)",
           verifyGridAfterIterations("grids/glider.txt", "grids/glider_iter4.txt", 4));
    report("Planeur torique (retour apres 24 iterations)",
           verifyGridAfterIterations("grids/glider.txt", "grids/glider.txt", 24, true));

    std::cout << "\nResultat : " << passed << "/" << total << " tests reussis." << std::endl;
    return (passed == total) ? 0 : 1;
}

int main() {
    return Tests::runAllTests();
}
