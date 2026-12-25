// Day 080 · STL Practice Day: Solving Problems with Containers and Algorithms
// Merging intervals and BFS shortest hops between substations
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::vector<std::pair<int, int>> outages{{9, 11}, {1, 3}, {2, 6}, {8, 10}, {15, 18}, {17, 20}};
    std::sort(outages.begin(), outages.end());
    std::vector<std::pair<int, int>> merged;
    for (auto [s, e] : outages) {
        if (merged.empty() || merged.back().second < s) merged.push_back({s, e});
        else merged.back().second = std::max(merged.back().second, e);
    }
    std::cout << "merged outage windows:";
    for (auto [s, e] : merged) std::cout << " [" << s << ',' << e << ']';
    std::cout << '\n';

    std::unordered_map<std::string, std::vector<std::string>> g;
    auto link = [&](const std::string& a, const std::string& b) { g[a].push_back(b); g[b].push_back(a); };
    link("Panipat", "Karnal"); link("Karnal", "Kurukshetra"); link("Kurukshetra", "Ambala"); link("Panipat", "Jind");
    link("Jind", "Kaithal"); link("Kaithal", "Kurukshetra"); link("Ambala", "Yamunanagar");
    std::unordered_map<std::string, std::string> parent{{"Jind", ""}};
    std::queue<std::string> q;
    q.push("Jind");
    while (!q.empty()) {
        auto cur = q.front(); q.pop();
        for (const auto& n : g[cur]) if (!parent.contains(n)) { parent[n] = cur; q.push(n); }
    }
    std::vector<std::string> path;
    for (std::string at = "Yamunanagar"; !at.empty(); at = parent[at]) path.push_back(at);
    std::reverse(path.begin(), path.end());
    std::cout << "fewest hops Jind -> Yamunanagar:";
    for (const auto& p : path) std::cout << ' ' << p;
    std::cout << '\n';
}
