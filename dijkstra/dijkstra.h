#pragma once

#include <vector>

namespace dijkstra {

struct Cable {
    int from;
    int to;
    int normalWeight;
    int reducedWeight;
    bool useReducedWeight;
};

struct Result {
    bool reachable;
    int distance;
    std::vector<int> path;
};

Result solve(int nodes, const std::vector<Cable> &cables, int source, int destination);

}
