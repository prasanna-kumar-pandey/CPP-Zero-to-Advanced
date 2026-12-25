// Day 113 · Graph Algorithms: BFS, DFS, Topological Sort, Dijkstra and Union-Find
// Topological sort: the order of commissioning tasks
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> tasks{"civil works", "earthing", "mount panels", "lay cables", "install inverter", "wire DB", "testing", "grid sync"};
    std::vector<std::pair<int, int>> before{{0, 1}, {0, 2}, {2, 3}, {1, 5}, {3, 4}, {4, 5}, {5, 6}, {6, 7}};   // first must happen before second
    std::size_t n = tasks.size();
    std::vector<std::vector<int>> g(n);
    std::vector<int> indeg(n);
    for (auto [a, b] : before) { g[static_cast<std::size_t>(a)].push_back(b); ++indeg[static_cast<std::size_t>(b)]; }
    std::queue<int> ready;                                         // Kahn's algorithm
    for (std::size_t i = 0; i < n; ++i) if (indeg[i] == 0) ready.push(static_cast<int>(i));
    std::vector<int> order;
    while (!ready.empty()) {
        int u = ready.front(); ready.pop();
        order.push_back(u);
        for (int v : g[static_cast<std::size_t>(u)]) if (--indeg[static_cast<std::size_t>(v)] == 0) ready.push(v);
    }
    if (order.size() != n) { std::cout << "cycle in dependencies!\n"; return 1; }
    for (std::size_t i = 0; i < order.size(); ++i) std::cout << i + 1 << ". " << tasks[static_cast<std::size_t>(order[i])] << '\n';
}
