#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

int main() {
    int nodes, cables;
    std::cin >> nodes >> cables;
    std::vector<std::vector<std::pair<int, int>>> graph(nodes);

    for (int i = 0; i < cables; ++i) {
        int from, to, normal, reduced;
        char mode;
        std::cin >> from >> to >> normal >> reduced >> mode;
        int weight = mode == 'R' ? reduced : normal;
        graph[from].push_back({to, weight});
        graph[to].push_back({from, weight});
    }

    int source, destination;
    std::cin >> source >> destination;
    const int infinity = std::numeric_limits<int>::max();
    std::vector<int> distance(nodes, infinity), previous(nodes, -1);
    using State = std::pair<int, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> queue;
    distance[source] = 0;
    queue.push({0, source});

    while (!queue.empty()) {
        auto [currentDistance, node] = queue.top();
        queue.pop();
        if (currentDistance != distance[node]) continue;
        for (auto [next, weight] : graph[node]) {
            if (currentDistance + weight < distance[next]) {
                distance[next] = currentDistance + weight;
                previous[next] = node;
                queue.push({distance[next], next});
            }
        }
    }

    if (distance[destination] == infinity) {
        std::cout << "No existe un camino\n";
        return 0;
    }

    std::vector<int> path;
    for (int node = destination; node != -1; node = previous[node]) path.push_back(node);
    std::reverse(path.begin(), path.end());
    std::cout << "Distancia minima: " << distance[destination] << "\nCamino: ";
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) std::cout << " -> ";
        std::cout << path[i];
    }
    std::cout << '\n';
}
