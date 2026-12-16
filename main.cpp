#include "dijkstra/dijkstra.h"
#include "programacion_dinamica/programacion_dinamica.h"
#include "union_find/union_find.h"

#include <array>
#include <iostream>
#include <utility>
#include <vector>

void runUnionFind() {
    int computers, connections; std::cin >> computers >> connections;
    std::vector<std::pair<int, int>> edges(connections);
    for (auto &edge : edges) std::cin >> edge.first >> edge.second;
    int first, second, target; std::cin >> first >> second >> target;
    union_find::Result result = union_find::solve(computers, edges, first, second, target);
    std::cout << (result.sameNetwork ? "Misma red\n" : "Redes diferentes\n") << "Computadoras conectadas a " << target << ": ";
    for (size_t i = 0; i < result.connectedComputers.size(); ++i) { if (i) std::cout << ", "; std::cout << result.connectedComputers[i]; }
    std::cout << "\nTotal: " << result.connectedComputers.size() << '\n';
}

void runProgramacionDinamica() {
    int days; std::cin >> days; std::vector<std::array<int, 3>> happiness(days);
    for (auto &day : happiness) std::cin >> day[0] >> day[1] >> day[2];
    programacion_dinamica::Result result = programacion_dinamica::solve(happiness);
    const char *names[] = {"A", "B", "C"}; std::cout << "Felicidad maxima: " << result.maximumHappiness << "\nActividades: ";
    for (size_t i = 0; i < result.activities.size(); ++i) { if (i) std::cout << " -> "; std::cout << names[result.activities[i]]; }
    std::cout << '\n';
}

void runDijkstra() {
    int nodes, cables; std::cin >> nodes >> cables; std::vector<dijkstra::Cable> graph(cables);
    for (auto &cable : graph) { char mode; std::cin >> cable.from >> cable.to >> cable.normalWeight >> cable.reducedWeight >> mode; cable.useReducedWeight = mode == 'R'; }
    int source, destination; std::cin >> source >> destination;
    dijkstra::Result result = dijkstra::solve(nodes, graph, source, destination);
    if (!result.reachable) { std::cout << "No existe un camino\n"; return; }
    std::cout << "Distancia minima: " << result.distance << "\nCamino: ";
    for (size_t i = 0; i < result.path.size(); ++i) { if (i) std::cout << " -> "; std::cout << result.path[i]; }
    std::cout << '\n';
}

int main() {
    int option; std::cout << "1. Union-Find\n2. Programacion dinamica\n3. Dijkstra\nOpcion: "; std::cin >> option;
    try {
        if (option == 1) runUnionFind(); else if (option == 2) runProgramacionDinamica(); else if (option == 3) runDijkstra(); else std::cout << "Opcion invalida\n";
    } catch (const std::exception &error) { std::cerr << "Error: " << error.what() << '\n'; return 1; }
}
