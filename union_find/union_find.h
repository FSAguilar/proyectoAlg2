#pragma once

#include <utility>
#include <vector>

namespace union_find {

struct Result {
    bool sameNetwork;
    int networkCount;
};

Result solve(int computers, const std::vector<std::pair<int, int>> &connections,
             int firstComputer, int secondComputer);

}
