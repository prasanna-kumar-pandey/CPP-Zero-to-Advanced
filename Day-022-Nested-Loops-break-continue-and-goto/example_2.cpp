// Day 022 · Nested Loops, break, continue and goto
// break, continue and leaving nested loops cleanly
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <optional>
#include <utility>
#include <vector>

std::optional<std::pair<int, int>> findOverVoltage(const std::vector<std::vector<int>>& grid, int limit) {
    for (int r = 0; r < static_cast<int>(grid.size()); ++r)
        for (int c = 0; c < static_cast<int>(grid[static_cast<std::size_t>(r)].size()); ++c)
            if (grid[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] > limit) return std::pair{r, c};   // return leaves both loops
    return std::nullopt;
}

int main() {
    std::vector<std::vector<int>> readings{{230, 231, 229}, {228, -1, 230}, {233, 262, 229}, {230, 230, 231}};
    for (std::size_t row = 0; row < readings.size(); ++row) {
        bool fault = false;
        for (int v : readings[row]) {
            if (v < 0) { fault = true; break; }            // stop scanning this row
        }
        if (fault) { std::cout << "row " << row << ": faulty sensor, skipped\n"; continue; }
        std::cout << "row " << row << ": readings OK\n";
    }
    if (auto pos = findOverVoltage(readings, 253))
        std::cout << "first over-voltage at row " << pos->first << ", column " << pos->second << '\n';
}
