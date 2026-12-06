#ifndef GRID_HPP
#define GRID_HPP

#include <vector>
#include "core/cell.hpp"
#include "core/rule.hpp"

class Grid {
private:
    int rows;
    int cols;
    std::vector<std::vector<Cell>> cells;
    Rule* rule;
    bool toric;

public:
    Grid(int rows = 0, int cols = 0, Rule* rule = nullptr, bool toric = false);

    int getRows() const;
    int getCols() const;
    Rule* getRule() const;
    void setRule(Rule* newRule);
    bool isToric() const;
    void setToric(bool value);

    Cell& getCell(int row, int col);
    const Cell& getCell(int row, int col) const;
    void setCellState(int row, int col, bool alive);

    int countAliveNeighbors(int row, int col) const;
    void computeNextGeneration(Grid& nextGrid) const;
    bool isEqual(const Grid& other) const;
    bool operator==(const Grid& other) const;
};

#endif
