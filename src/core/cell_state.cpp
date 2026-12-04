#include "core/cell_state.hpp"

bool AliveState::isAlive() const {
    return true;
}

CellState* AliveState::clone() const {
    return new AliveState();
}

bool DeadState::isAlive() const {
    return false;
}

CellState* DeadState::clone() const {
    return new DeadState();
}
