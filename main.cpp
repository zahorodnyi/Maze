#include "maze.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <cstdlib>
#include <cerrno>
#include <climits>

constexpr double DEFAULT_RULE_MIN = 0.3;
constexpr double DEFAULT_RULE_MAX = 0.7;


static void printUsage(const char * prog) {
    std::cerr
        << "Usage: " << prog << " <width> <height> [traps]\n"
        << " <width>, <height> : integers >= 7, (even values are bumped to the next odd)\n"
        << " [traps]           : optional integer in [0..5], default 0\n";
}

static int parseInput(const char * s, const char * name, int minAllowed = 0, int maxAllowed = INT_MAX) {
    if (!s || !*s) {
        throw std::invalid_argument(std::string("Argument: '") + name + "' is empty");
    }

    errno = 0;
    char * end = nullptr;
    long v = std::strtol(s, &end, 10);

    if (errno == ERANGE || end == s || *end != '\0') {
        throw std::invalid_argument(std::string("Argument: '") + name + "' must be an integer. Got: '" + s + "'");
    }
    if (v < minAllowed || v > maxAllowed) {
        throw std::out_of_range(std::string("Argument: '") + name + "' must be in range [" + std::to_string(minAllowed) + " .. " + std::to_string(maxAllowed) + "]. Got: '" + s + "'");
    }

    return static_cast<int>(v);
}


int main(int argc, char ** argv) {
    try {
        if (argc < 3) {
            throw std::runtime_error("Not enough arguments: expected <width> <height> [traps]");
        }

        const int W = parseInput(argv[1], "width", 7);
        const int H = parseInput(argv[2], "height", 7);
        const int traps = (argc >= 4) ? parseInput(argv[3], "traps", 0, 5) : 0;

        MazeGenerator maze(W, H);
        maze.setRuleRange(DEFAULT_RULE_MIN, DEFAULT_RULE_MAX);
        maze.generate();
        maze.addEntranceExit();
        maze.addTreasure();
        if (traps > 0) maze.addTraps(traps);
        maze.print();

        return EXIT_SUCCESS;
    }
    catch (const std::exception & ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }
}
