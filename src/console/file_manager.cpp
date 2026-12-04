#include "console/file_manager.hpp"
#include <fstream>
#include <stdexcept>
#include <filesystem>

Grid FileManager::loadGrid(const std::string& filePath, Rule* rule) {
    std::ifstream in(filePath);
    if (!in) throw std::runtime_error("Echec de l'ouverture du fichier : " + filePath);
    int row, col;
    if (!(in >> row >> col) || row <= 0 || col <= 0)
        throw std::runtime_error("Dimensions de grille invalides dans le fichier : " + filePath);
    Grid grid(row, col, rule);
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            int v;
            if (!(in >> v) || (v != 0 && v != 1))
                throw std::runtime_error("Valeur de cellule invalide dans le fichier : " + filePath);
            grid.setCellState(i, j, v == 1);
        }
    }
    return grid;
}

std::string FileManager::createOutputDirectory(const std::string& filePath) {
    std::filesystem::path p(filePath);
    std::filesystem::path out = p.parent_path() / (p.stem().string() + "_out");
    std::filesystem::create_directories(out);
    return out.string();
}

void FileManager::saveGrid(const Grid& grid, const std::string& outputDir, int iteration) {
    std::string outPath = outputDir + "/iter_" + std::to_string(iteration) + ".txt";
    std::ofstream out(outPath);
    if (!out) throw std::runtime_error("Echec de l'ecriture du fichier : " + outPath);
    out << grid.getRows() << " " << grid.getCols() << "\n";
    for (int i = 0; i < grid.getRows(); i++) {
        for (int j = 0; j < grid.getCols(); j++) {
            out << (grid.getCell(i, j).isAlive() ? 1 : 0) << (j + 1 < grid.getCols() ? " " : "");
        }
        out << "\n";
    }
}
