#pragma once
#include <string>
#include "core/grid.hpp"

class FileManager{
public:
    Grid loadGrid(std::string& filePath, Rule* rule);
    std::string creatOutputDirectory(std::string& filePath);
    void saveGrid(Grid& grid, std::string& outputDir, int iteration);
};