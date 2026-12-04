#include "console/file_manager.hpp"
#include <fstream>
#include <stdexcept>
#include <filesystem>

Grid FileManager::loadGrid(std::string& filePath, Rule* rule){
    std::ifstream in(filePath);
    if (!in) throw std::runtime_error("Echec de l'ouverture de "+filePath); // throw coupe la fonction direct
    int row, col;
    if (!(in >> row >> col) || row <= 0 || col <= 0) 
        throw std::runtime_error("Format d'entre invalide (ligne/colonne) de "+filePath);
    Grid grid(row, col, rule);
    for (int i=0; i<row; i++){
        for (int j=0; j<col; j++){
            int v;
            if (!(in >> v) || (v != 0 && v != 1))
                throw std::runtime_error("Valeur de cellule invalide dans "+filePath);
            grid.setCellState(i,j, v==1);
        }
    }
    return grid;
}

std::string FileManager::creatOutputDirectory(std::string& filePath){
    std::filesystem::path p(filePath);
    std::filesystem::path out = p.parent_path() / (p.stem().string() + "_out");
    std::filesystem::create_directories(out);
    return out.string();
}

void FileManager::saveGrid(Grid& grid, std::string& outputDir, int iteration){
    std::ofstream out(outputDir+"/iter_"+std::to_string(iteration)+".txt");
    out << grid.getRows() << " " << grid.getCols() << "\n";
    for (int i=0; i<grid.getRows(); i++){
        for (int j=0; j<grid.getCols(); j++){
            out << (grid.getCell(i,j).isAlive() ? 1 : 0) << (j+1<grid.getCols() ? " ": ""); // (condition) ? (true) : (false)
        }
        out << "\n";
    }
}