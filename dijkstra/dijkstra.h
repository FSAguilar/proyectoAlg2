#pragma once

#include <vector>

namespace dijkstra {

struct Cable {
    int from;
    int to;
    int normalWeight;
    int reducedWeight;
};

struct Result {
    bool reachable;
    long long distance;
    int reductionsUsed;
    std::vector<int> path;
};

Result solve(int nodes, const std::vector<Cable> &cables, int source, int destination, int maxReductions = 10);

}
