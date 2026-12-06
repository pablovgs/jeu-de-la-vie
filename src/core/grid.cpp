#include "core/grid.hpp"

Grid::Grid(int rows, int cols, Rule* rule, bool toric)
    : rows(rows),
      cols(cols),
      cells(rows, std::vector<Cell>(cols, Cell(false))),
      rule(rule),
      toric(toric) {}

int Grid::getRows() const {
    return rows;
}

int Grid::getCols() const {
    return cols;
}

Rule* Grid::getRule() const {
    return rule;
}

void Grid::setRule(Rule* newRule) {
    rule = newRule;
}

bool Grid::isToric() const {
    return toric;
}

void Grid::setToric(bool value) {
    toric = value;
}

Cell& Grid::getCell(int row, int col) {
    return cells[row][col];
}

const Cell& Grid::getCell(int row, int col) const {
    return cells[row][col];
}

void Grid::setCellState(int row, int col, bool alive) {
    if (row >= 0 && row < rows && col >= 0 && col < cols) {
        if (alive) {
            cells[row][col].setState(new AliveState());
        } else {
            cells[row][col].setState(new DeadState());
        }
    }
}

int Grid::countAliveNeighbors(int row, int col) const {
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) {
                continue;
            }
            int nr = row + dr;
            int nc = col + dc;
            if (toric) {
                nr = (nr % rows + rows) % rows;
                nc = (nc % cols + cols) % cols;
            } else if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                continue;
            }
            if (cells[nr][nc].isAlive()) {
                ++count;
            }
        }
    }
    return count;
}

void Grid::computeNextGeneration(Grid& nextGrid) const {
    if (rule == nullptr) {
        return;
    }
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int neighbors = countAliveNeighbors(r, c);
            bool nextAlive = rule->computeNextState(cells[r][c].isAlive(), neighbors);
            nextGrid.setCellState(r, c, nextAlive);
        }
    }
}

bool Grid::isEqual(const Grid& other) const {
    if (rows != other.rows || cols != other.cols) {
        return false;
    }
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (cells[r][c].isAlive() != other.cells[r][c].isAlive()) {
                return false;
            }
        }
    }
    return true;
}

bool Grid::operator==(const Grid& other) const {
    return isEqual(other);
}
