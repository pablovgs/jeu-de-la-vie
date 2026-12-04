#pragma once
#include <string>
#include "core/grid.hpp"

class FileManager {
public:
    static Grid loadGrid(const std::string& filePath, Rule* rule);
    static std::string createOutputDirectory(const std::string& filePath);
    static void saveGrid(const Grid& grid, const std::string& outputDir, int iteration);
};
