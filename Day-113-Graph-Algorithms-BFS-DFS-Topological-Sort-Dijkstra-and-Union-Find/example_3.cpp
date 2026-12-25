// Day 113 · Graph Algorithms: BFS, DFS, Topological Sort, Dijkstra and Union-Find
// Dijkstra with a priority queue and path reconstruction
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> bus{"Gen", "S1", "S2", "S3", "S4", "Load"};
    std::vector<std::vector<std::pair<int, double>>> g(bus.size());
    auto line = [&](int a, int b, double ohms) { g[static_cast<std::size_t>(a)].push_back({b, ohms}); g[static_cast<std::size_t>(b)].push_back({a, ohms}); };
    line(0, 1, 0.4); line(0, 2, 1.1); line(1, 2, 0.5); line(1, 3, 1.4); line(2, 3, 0.3); line(2, 4, 1.2); line(3, 5, 0.6); line(4, 5, 0.2);
    const double INF = std::numeric_limits<double>::infinity();
    std::vector<double> dist(bus.size(), INF);
    std::vector<int> prev(bus.size(), -1);
    using Item = std::pair<double, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[static_cast<std::size_t>(u)]) continue;           // stale entry
        for (auto [v, w] : g[static_cast<std::size_t>(u)])
            if (d + w < dist[static_cast<std::size_t>(v)]) { dist[static_cast<std::size_t>(v)] = d + w; prev[static_cast<std::size_t>(v)] = u; pq.push({dist[static_cast<std::size_t>(v)], v}); }
    }
    for (std::size_t t = 1; t < bus.size(); ++t) {
        std::vector<std::string> path;
        for (int at = static_cast<int>(t); at != -1; at = prev[static_cast<std::size_t>(at)]) path.push_back(bus[static_cast<std::size_t>(at)]);
        std::reverse(path.begin(), path.end());
        std::cout << bus[t] << ": " << dist[t] << " ohm via";
        for (const auto& p : path) std::cout << ' ' << p;
        std::cout << '\n';
    }
}
