#include "dijkstra.h"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>

namespace dijkstra {
namespace {

void validateNode(int node, int nodes) {
    if (node < 0 || node >= nodes) throw std::invalid_argument("El nodo está fuera de rango.");
}

}

Result solve(int nodes, const std::vector<Cable> &cables, int source, int destination) {
    if (nodes <= 0 || nodes > 10) throw std::invalid_argument("La cantidad de nodos debe estar entre 1 y 10.");
    validateNode(source, nodes); validateNode(destination, nodes);
    std::vector<std::vector<std::pair<int, int>>> graph(nodes);
    for (const Cable &cable : cables) {
        validateNode(cable.from, nodes); validateNode(cable.to, nodes);
        if (cable.normalWeight < 0 || cable.reducedWeight < 0) throw std::invalid_argument("Los pesos no pueden ser negativos.");
        int weight = cable.useReducedWeight ? cable.reducedWeight : cable.normalWeight;
        graph[cable.from].push_back({cable.to, weight}); graph[cable.to].push_back({cable.from, weight});
    }
    const int infinity = std::numeric_limits<int>::max();
    std::vector<int> distance(nodes, infinity), previous(nodes, -1);
    using State = std::pair<int, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> queue;
    distance[source] = 0; queue.push({0, source});
    while (!queue.empty()) {
        auto [currentDistance, node] = queue.top(); queue.pop();
        if (currentDistance != distance[node]) continue;
        for (auto [next, weight] : graph[node]) if (currentDistance <= infinity - weight && currentDistance + weight < distance[next]) {
            distance[next] = currentDistance + weight; previous[next] = node; queue.push({distance[next], next});
        }
    }
    if (distance[destination] == infinity) return {false, 0, {}};
    std::vector<int> path;
    for (int node = destination; node != -1; node = previous[node]) path.push_back(node);
    std::reverse(path.begin(), path.end());
    return {true, distance[destination], path};
}

}
