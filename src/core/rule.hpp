#ifndef RULE_HPP
#define RULE_HPP

class Rule {
public:
    virtual ~Rule() = default;
    virtual bool computeNextState(bool currentlyAlive, int aliveNeighbors) const = 0;
};

#endif
