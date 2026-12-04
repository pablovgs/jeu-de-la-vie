#include "core/cell.hpp"

Cell::Cell(bool alive) {
    if (alive) {
        state = new AliveState();
    } else {
        state = new DeadState();
    }
}

Cell::Cell(const Cell& other) {
    state = other.state->clone();
}

Cell& Cell::operator=(const Cell& other) {
    if (this != &other) {
        delete state;
        state = other.state->clone();
    }
    return *this;
}

Cell::~Cell() {
    delete state;
}

bool Cell::isAlive() const {
    return state->isAlive();
}

void Cell::setState(CellState* newState) {
    if (newState != nullptr && newState != state) {
        delete state;
        state = newState;
    }
}
