#include "union_find.h"

#include <numeric>
#include <stdexcept>

namespace union_find {
namespace {

class DisjointSet {
    std::vector<int> parent, size;

public:
    explicit DisjointSet(int n) : parent(n), size(n, 1) { std::iota(parent.begin(), parent.end(), 0); }
    int find(int node) { return parent[node] == node ? node : parent[node] = find(parent[node]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a; size[a] += size[b];
    }
};

void validateNode(int node, int computers) {
    if (node < 0 || node >= computers) throw std::invalid_argument("El nodo está fuera de rango.");
}

}

Result solve(int computers, const std::vector<std::pair<int, int>> &connections,
             int firstComputer, int secondComputer, int targetComputer) {
    if (computers <= 0) throw std::invalid_argument("Debe existir al menos una computadora.");
    validateNode(firstComputer, computers); validateNode(secondComputer, computers); validateNode(targetComputer, computers);
    DisjointSet network(computers);
    for (const auto &[a, b] : connections) { validateNode(a, computers); validateNode(b, computers); network.unite(a, b); }
    Result result{network.find(firstComputer) == network.find(secondComputer), {}};
    for (int computer = 0; computer < computers; ++computer)
        if (network.find(computer) == network.find(targetComputer)) result.connectedComputers.push_back(computer);
    return result;
}

}
