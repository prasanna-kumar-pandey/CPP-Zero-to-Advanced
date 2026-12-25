// Day 113 · Graph Algorithms: BFS, DFS, Topological Sort, Dijkstra and Union-Find
// Union-find and Kruskal's minimum spanning tree for laying cables
// Compile: g++ -std=c++20 -Wall -Wextra example_4.cpp -o example_4
// Run:     ./example_4      (Windows: example_4.exe)
#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <tuple>
#include <vector>

class DisjointSet {
public:
    explicit DisjointSet(std::size_t n) : parent_(n), rank_(n) { std::iota(parent_.begin(), parent_.end(), 0); }
    std::size_t find(std::size_t x) { return parent_[x] == x ? x : parent_[x] = find(parent_[x]); }   // path compression
    bool unite(std::size_t a, std::size_t b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rank_[a] < rank_[b]) std::swap(a, b);
        parent_[b] = a;
        if (rank_[a] == rank_[b]) ++rank_[a];
        return true;
    }
private:
    std::vector<std::size_t> parent_, rank_;
};

int main() {
    std::vector<std::string> blocks{"Admin", "Library", "Hostel", "Lab", "Canteen", "Sports"};
    std::vector<std::tuple<int, std::size_t, std::size_t>> cables{{120, 0, 1}, {300, 0, 2}, {90, 1, 3}, {150, 1, 2}, {200, 2, 4}, {80, 3, 4}, {260, 4, 5}, {170, 2, 5}, {310, 0, 5}};
    std::sort(cables.begin(), cables.end());
    DisjointSet ds(blocks.size());
    int total = 0;
    for (auto [metres, a, b] : cables)
        if (ds.unite(a, b)) { total += metres; std::cout << blocks[a] << " - " << blocks[b] << ": " << metres << " m\n"; }
    std::cout << "minimum cable length " << total << " m\n";
}
