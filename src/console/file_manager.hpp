#pragma once
#include <string>
#include "core/grid.hpp"

class FileManager{
public:
    static Grid loadGrid(std::string& filePath, Rule* rule);
    static std::string creatOutputDirectory(std::string& filePath);
    static void saveGrid(Grid& grid, std::string& outputDir, int iteration);
};