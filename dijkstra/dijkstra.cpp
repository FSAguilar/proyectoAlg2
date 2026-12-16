#include "dijkstra.h"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace dijkstra {
namespace {

struct Edge { int to; int normal; int reduced; };
struct Previous { int node = -1; int reductions = -1; };

void validateNode(int node, int nodes) {
    if (node < 0 || node >= nodes) throw std::invalid_argument("El nodo está fuera de rango.");
}

}

Result solve(int nodes, const std::vector<Cable> &cables, int source, int destination, int maxReductions) {
    if (nodes <= 0) throw std::invalid_argument("La cantidad de nodos debe ser positiva.");
    if (maxReductions < 0) throw std::invalid_argument("La cantidad de reducciones no puede ser negativa.");
    validateNode(source, nodes); validateNode(destination, nodes);
    std::vector<std::vector<Edge>> graph(nodes);
    for (const Cable &cable : cables) {
        validateNode(cable.from, nodes); validateNode(cable.to, nodes);
        if (cable.normalWeight < 0 || cable.reducedWeight < 0) throw std::invalid_argument("Los pesos no pueden ser negativos.");
        graph[cable.from].push_back({cable.to, cable.normalWeight, cable.reducedWeight});
        graph[cable.to].push_back({cable.from, cable.normalWeight, cable.reducedWeight});
    }

    const long long infinity = std::numeric_limits<long long>::max();
    std::vector<std::vector<long long>> distance(nodes, std::vector<long long>(maxReductions + 1, infinity));
    std::vector<std::vector<Previous>> previous(nodes, std::vector<Previous>(maxReductions + 1));
    using State = std::tuple<long long, int, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> queue;
    distance[source][0] = 0; queue.push({0, source, 0});

    while (!queue.empty()) {
        auto [currentDistance, node, reductions] = queue.top(); queue.pop();
        if (currentDistance != distance[node][reductions]) continue;
        for (const Edge &edge : graph[node]) {
            if (currentDistance <= infinity - edge.normal && currentDistance + edge.normal < distance[edge.to][reductions]) {
                distance[edge.to][reductions] = currentDistance + edge.normal;
                previous[edge.to][reductions] = {node, reductions};
                queue.push({distance[edge.to][reductions], edge.to, reductions});
            }
            if (reductions < maxReductions && currentDistance <= infinity - edge.reduced && currentDistance + edge.reduced < distance[edge.to][reductions + 1]) {
                distance[edge.to][reductions + 1] = currentDistance + edge.reduced;
                previous[edge.to][reductions + 1] = {node, reductions};
                queue.push({distance[edge.to][reductions + 1], edge.to, reductions + 1});
            }
        }
    }

    int bestReductions = 0;
    for (int reductions = 1; reductions <= maxReductions; ++reductions)
        if (distance[destination][reductions] < distance[destination][bestReductions]) bestReductions = reductions;
    if (distance[destination][bestReductions] == infinity) return {false, 0, 0, {}};

    std::vector<int> path;
    for (int node = destination, reductions = bestReductions; node != -1;) {
        path.push_back(node);
        Previous step = previous[node][reductions];
        node = step.node; reductions = step.reductions;
    }
    std::reverse(path.begin(), path.end());
    return {true, distance[destination][bestReductions], bestReductions, path};
}

}
