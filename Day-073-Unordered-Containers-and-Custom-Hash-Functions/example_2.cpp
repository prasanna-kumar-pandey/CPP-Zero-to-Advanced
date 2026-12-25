// Day 073 · Unordered Containers and Custom Hash Functions
// Hashing your own types: a grid position key
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cstddef>
#include <functional>
#include <iostream>
#include <unordered_map>
#include <unordered_set>

struct Pos {
    int row, col;
    bool operator==(const Pos&) const = default;
};

template <>
struct std::hash<Pos> {                                       // specialise std::hash
    std::size_t operator()(const Pos& p) const noexcept {
        std::size_t h1 = std::hash<int>{}(p.row), h2 = std::hash<int>{}(p.col);
        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1 << 6) + (h1 >> 2));   // boost-style hash combine
    }
};

struct PairHash {                                             // or pass a hasher as a template argument
    std::size_t operator()(const std::pair<int, int>& p) const noexcept { return std::hash<long long>{}((static_cast<long long>(p.first) << 32) ^ p.second); }
};

int main() {
    std::unordered_set<Pos> mines{{1, 2}, {3, 4}, {5, 5}};
    std::cout << std::boolalpha << "mine at (3,4)? " << mines.contains({3, 4}) << ", at (4,3)? " << mines.contains({4, 3}) << '\n';
    std::unordered_map<std::pair<int, int>, double, PairHash> lineFlow{{{1, 2}, 120.5}, {{2, 3}, 80.2}};
    std::cout << "flow on line 1-2: " << lineFlow.at({1, 2}) << " MW\n";
}
