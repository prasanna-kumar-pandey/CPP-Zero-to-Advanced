// Day 114 · Dynamic Programming
// 0/1 knapsack: choosing loads under a generator limit (with the chosen items)
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>
#include <vector>

struct Load { std::string name; int kw; int priority; };

int main() {
    std::vector<Load> loads{{"hospital wing", 40, 100}, {"water pumps", 30, 70}, {"street lights", 15, 30}, {"offices", 25, 40}, {"school", 20, 45}, {"mall", 35, 35}};
    const int capacity = 100;
    std::size_t n = loads.size();
    std::vector<std::vector<int>> dp(n + 1, std::vector<int>(capacity + 1));    // dp[i][w] = best priority with the first i loads and w kW
    for (std::size_t i = 1; i <= n; ++i)
        for (int w = 0; w <= capacity; ++w) {
            dp[i][static_cast<std::size_t>(w)] = dp[i - 1][static_cast<std::size_t>(w)];
            if (loads[i - 1].kw <= w) dp[i][static_cast<std::size_t>(w)] = std::max(dp[i][static_cast<std::size_t>(w)], dp[i - 1][static_cast<std::size_t>(w - loads[i - 1].kw)] + loads[i - 1].priority);
        }
    std::cout << "best total priority: " << dp[n][capacity] << "\nsupplied:";
    int w = capacity, used = 0;
    for (std::size_t i = n; i > 0; --i)
        if (dp[i][static_cast<std::size_t>(w)] != dp[i - 1][static_cast<std::size_t>(w)]) { std::cout << " [" << loads[i - 1].name << ']'; w -= loads[i - 1].kw; used += loads[i - 1].kw; }
    std::cout << "\nusing " << used << " of " << capacity << " kW\n";
}
