#include <iostream>
#include <numeric>
#include <vector>

class UnionFind {
    std::vector<int> parent, size;

public:
    explicit UnionFind(int n) : parent(n), size(n, 1) { std::iota(parent.begin(), parent.end(), 0); }

    int find(int node) {
        return parent[node] == node ? node : parent[node] = find(parent[node]);
    }

    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }
};

int main() {
    int computers, connections;
    std::cin >> computers >> connections;
    UnionFind network(computers);

    for (int i = 0; i < connections; ++i) {
        int a, b;
        std::cin >> a >> b;
        network.unite(a, b);
    }

    int a, b, target;
    std::cin >> a >> b >> target;
    std::cout << (network.find(a) == network.find(b) ? "Misma red\n" : "Redes diferentes\n");
    std::cout << "Computadoras conectadas a " << target << ": ";
    int total = 0;
    for (int computer = 0; computer < computers; ++computer) {
        if (network.find(computer) == network.find(target)) {
            if (total++) std::cout << ", ";
            std::cout << computer;
        }
    }
    std::cout << "\nTotal: " << total << '\n';
}
