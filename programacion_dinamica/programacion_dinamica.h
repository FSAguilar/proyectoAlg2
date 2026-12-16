#pragma once

#include <array>
#include <vector>

namespace programacion_dinamica {

struct Result {
    int maximumHappiness;
    std::vector<int> activities;
};

Result solve(const std::vector<std::array<int, 3>> &happiness);

}
