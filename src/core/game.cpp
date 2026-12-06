#include "core/game.hpp"
#include "console/file_manager.hpp"
#include "console/console.hpp"
#include "gui/gui.hpp"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>

Game::Game(int argc, char* argv[]) : currentGrid(1, 1, &rule) {
    std::cout << "=== Jeu de la Vie ===\n";
    askFile(argc, argv);
}

void Game::askFile(int argc, char* argv[]) {
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--toric") {
            toric = true;
        } else {
            filePath = arg;
        }
    }

    while (true) {
        if (filePath.empty()) {
            std::cout << "Chemin du fichier d'entree : ";
            std::getline(std::cin, filePath);
        }
        try {
            currentGrid = FileManager::loadGrid(filePath, &rule);
            currentGrid.setToric(toric);
            if (toric) std::cout << "Mode torique active.\n";
            return;
        } catch (const std::exception& e) {
            std::cerr << "Erreur : " << e.what() << "\n";
            filePath.clear();
        }
    }
}

int Game::askMode() const {
    int mode = 0;
    while (mode != 1 && mode != 2) {
        std::cout << "Mode d'affichage (1 = Console, 2 = Graphique) : ";
        if (!(std::cin >> mode)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    return mode;
}

void Game::run() {
    if (askMode() == 1) runConsole();
    else runGraphic();
}

void Game::runConsole() {
    int maxIterations = 0;
    while (maxIterations <= 0) {
        std::cout << "Nombre d'iterations max : ";
        if (!(std::cin >> maxIterations)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
    std::string outDir = FileManager::createOutputDirectory(filePath);
    Console console;
    Grid nextGrid = currentGrid;

    console.displayAndSave(currentGrid, outDir, 0);
    for (int i = 1; i <= maxIterations; ++i) {
        currentGrid.computeNextGeneration(nextGrid);
        if (currentGrid.isEqual(nextGrid)) {
            std::cout << "Grille stable apres " << i - 1 << " iterations.\n";
            break;
        }
        std::swap(currentGrid, nextGrid);
        console.displayAndSave(currentGrid, outDir, i);
    }
    std::cout << "Fin de la simulation. Resultats sauvegardes dans : " << outDir << "\n";
}

void Game::runGraphic() {
    int maxDim = std::max(currentGrid.getRows(), currentGrid.getCols());
    int cellSize = (maxDim <= 20) ? 30 : (maxDim <= 50 ? 15 : 10);
    sf::RenderWindow window(sf::VideoMode(currentGrid.getCols() * cellSize,
                                          currentGrid.getRows() * cellSize),
                            "Jeu de la Vie");
    GUI gui(cellSize, window);
    gui.displayControls();
    Grid nextGrid = currentGrid;
    sf::Clock clock;

    while (window.isOpen()) {
        gui.handleEvents();

        bool step = gui.isStepRequested();
        bool timeUp = !gui.isPaused() &&
                      clock.getElapsedTime().asSeconds() >= gui.getDelay();

        if (step || timeUp) {
            currentGrid.computeNextGeneration(nextGrid);
            std::swap(currentGrid, nextGrid);
            clock.restart();
            if (step) gui.clearStepFlag();
        }

        gui.render(currentGrid);
    }
}