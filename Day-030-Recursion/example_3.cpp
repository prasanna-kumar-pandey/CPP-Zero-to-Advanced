// Day 030 · Recursion
// Tower of Hanoi, permutations and N-Queens
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

int moves = 0;
void hanoi(int n, char from, char to, char via) {
    if (n == 0) return;
    hanoi(n - 1, from, via, to);
    if (++moves <= 7) std::cout << "  move " << moves << ": disk " << n << ' ' << from << " -> " << to << '\n';
    hanoi(n - 1, via, to, from);
}

void permute(std::string& s, std::size_t k, std::vector<std::string>& out) {
    if (k == s.size()) { out.push_back(s); return; }
    for (std::size_t i = k; i < s.size(); ++i) { std::swap(s[k], s[i]); permute(s, k + 1, out); std::swap(s[k], s[i]); }   // backtrack
}

int solutions = 0;
void queens(std::vector<int>& col, int row) {
    int n = static_cast<int>(col.size());
    if (row == n) { ++solutions; return; }
    for (int c = 0; c < n; ++c) {
        bool safe = true;
        for (int r = 0; r < row && safe; ++r) safe = col[static_cast<std::size_t>(r)] != c && std::abs(col[static_cast<std::size_t>(r)] - c) != row - r;
        if (safe) { col[static_cast<std::size_t>(row)] = c; queens(col, row + 1); }
    }
}

int main() {
    hanoi(4, 'A', 'C', 'B');
    std::cout << "4 disks need " << moves << " moves (2^4 - 1)\n";
    std::string phases = "RYB";
    std::vector<std::string> perms;
    permute(phases, 0, perms);
    std::cout << "permutations of RYB:";
    for (const auto& p : perms) std::cout << ' ' << p;
    std::vector<int> col(8);
    queens(col, 0);
    std::cout << "\n8 queens has " << solutions << " solutions\n";
}
