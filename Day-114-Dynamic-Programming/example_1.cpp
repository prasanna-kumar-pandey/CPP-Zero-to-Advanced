// Day 114 · Dynamic Programming
// Memoisation vs tabulation: climbing stairs and coin change
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <climits>
#include <iostream>
#include <unordered_map>
#include <vector>

long long ways(int n, std::unordered_map<int, long long>& memo) {      // top-down: steps of 1 or 2
    if (n <= 1) return 1;
    if (auto it = memo.find(n); it != memo.end()) return it->second;
    return memo[n] = ways(n - 1, memo) + ways(n - 2, memo);
}

int minCoins(const std::vector<int>& coins, int amount) {              // bottom-up
    std::vector<int> dp(static_cast<std::size_t>(amount) + 1, INT_MAX);
    dp[0] = 0;
    for (int a = 1; a <= amount; ++a)
        for (int c : coins)
            if (c <= a && dp[static_cast<std::size_t>(a - c)] != INT_MAX) dp[static_cast<std::size_t>(a)] = std::min(dp[static_cast<std::size_t>(a)], dp[static_cast<std::size_t>(a - c)] + 1);
    return dp[static_cast<std::size_t>(amount)] == INT_MAX ? -1 : dp[static_cast<std::size_t>(amount)];
}

long long countWays(const std::vector<int>& coins, int amount) {       // number of combinations
    std::vector<long long> dp(static_cast<std::size_t>(amount) + 1);
    dp[0] = 1;
    for (int c : coins) for (int a = c; a <= amount; ++a) dp[static_cast<std::size_t>(a)] += dp[static_cast<std::size_t>(a - c)];
    return dp[static_cast<std::size_t>(amount)];
}

int main() {
    std::unordered_map<int, long long> memo;
    std::cout << "ways to climb 50 stairs: " << ways(50, memo) << '\n';
    std::vector<int> notes{1, 2, 5, 10, 20, 50, 100, 200, 500};
    std::cout << "fewest notes for Rs 1288: " << minCoins(notes, 1288) << '\n';
    std::cout << "fewest coins of {4, 7} for 15: " << minCoins({4, 7}, 15) << ", for 9: " << minCoins({4, 7}, 9) << '\n';
    std::cout << "ways to make Rs 100 with {1, 2, 5, 10}: " << countWays({1, 2, 5, 10}, 100) << '\n';
}
