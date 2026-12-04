#ifndef CELL_HPP
#define CELL_HPP

#include "core/cell_state.hpp"

class Cell {
private:
    CellState* state;

public:
    Cell(bool alive = false);
    Cell(const Cell& other);
    Cell& operator=(const Cell& other);
    ~Cell();

    bool isAlive() const;
    void setState(CellState* newState);
};

#endif
