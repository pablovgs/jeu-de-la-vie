#ifndef CONWAY_RULE_HPP
#define CONWAY_RULE_HPP

#include "core/rule.hpp"

class ConwayRule : public Rule {
public:
    bool computeNextState(bool currentlyAlive, int aliveNeighbors) const override;
};

#endif
