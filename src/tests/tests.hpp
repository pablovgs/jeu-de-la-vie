#ifndef TESTS_HPP
#define TESTS_HPP

#include <string>

class Tests {
public:
    static bool verifyGridAfterIterations(
        const std::string& inputPath,
        const std::string& expectedPath,
        int iterations
    );
    static bool testConwayRule();
    static bool testCountNeighbors();
    static int runAllTests();
};

#endif
