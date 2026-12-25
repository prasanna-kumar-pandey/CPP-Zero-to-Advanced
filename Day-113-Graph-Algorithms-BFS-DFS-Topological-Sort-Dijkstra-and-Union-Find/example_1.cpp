// Day 113 · Graph Algorithms: BFS, DFS, Topological Sort, Dijkstra and Union-Find
// BFS, DFS, connected components and cycle detection
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main() {
    int n = 9;
    std::vector<std::vector<int>> g(static_cast<std::size_t>(n));
    auto edge = [&](int a, int b) { g[static_cast<std::size_t>(a)].push_back(b); g[static_cast<std::size_t>(b)].push_back(a); };
    edge(0, 1); edge(0, 2); edge(1, 3); edge(2, 3); edge(3, 4); edge(5, 6); edge(7, 8);
    std::vector<int> dist(static_cast<std::size_t>(n), -1);
    std::queue<int> q;
    dist[0] = 0;
    q.push(0);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[static_cast<std::size_t>(u)]) if (dist[static_cast<std::size_t>(v)] < 0) { dist[static_cast<std::size_t>(v)] = dist[static_cast<std::size_t>(u)] + 1; q.push(v); }
    }
    std::cout << "BFS hops from 0:";
    for (int i = 0; i < n; ++i) std::cout << ' ' << i << '=' << dist[static_cast<std::size_t>(i)];
    std::vector<int> comp(static_cast<std::size_t>(n), -1);
    bool cycle = false;
    std::function<void(int, int, int)> dfs = [&](int u, int parent, int c) {
        comp[static_cast<std::size_t>(u)] = c;
        for (int v : g[static_cast<std::size_t>(u)]) {
            if (comp[static_cast<std::size_t>(v)] < 0) dfs(v, u, c);
            else if (v != parent) cycle = true;          // visited and not our parent: a cycle
        }
    };
    int components = 0;
    for (int i = 0; i < n; ++i) if (comp[static_cast<std::size_t>(i)] < 0) dfs(i, -1, components++);
    std::cout << "\ncomponents: " << components << ", component of node 6: " << comp[6] << ", graph has a cycle: " << std::boolalpha << cycle << '\n';
}
