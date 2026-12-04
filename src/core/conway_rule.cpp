#include "core/conway_rule.hpp"

bool ConwayRule::computeNextState(bool currentlyAlive, int aliveNeighbors) const {
    if (currentlyAlive) {
        return aliveNeighbors == 2 || aliveNeighbors == 3;
    }
    return aliveNeighbors == 3;
}
