# Day 114 · Dynamic Programming

_Data Structures and Algorithms in C++_

DP = recursion + remembering results of overlapping subproblems.
1. Define the **state** (what `dp[i][j]` means).
2. Write the **transition** (how a state is built from smaller ones).
3. Set the **base cases**.
4. Choose **top-down** (memoised recursion) or **bottom-up** (table), and the order of filling.
5. Often the table can be reduced to one or two rows.
Classic problems: Fibonacci / stairs, coin change, 0/1 knapsack, longest common subsequence, edit distance, longest increasing subsequence, matrix-chain multiplication, grid paths, partition, rod cutting.

## Examples

### Example 1: Memoisation vs tabulation: climbing stairs and coin change  ([`example_1.cpp`](example_1.cpp))

```cpp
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
```

### Example 2: 0/1 knapsack: choosing loads under a generator limit (with the chosen items)  ([`example_2.cpp`](example_2.cpp))

```cpp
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
```

### Example 3: Longest common subsequence, edit distance and longest increasing subsequence  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

std::string lcs(const std::string& a, const std::string& b) {
    std::vector<std::vector<int>> dp(a.size() + 1, std::vector<int>(b.size() + 1));
    for (std::size_t i = 1; i <= a.size(); ++i)
        for (std::size_t j = 1; j <= b.size(); ++j)
            dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1 : std::max(dp[i - 1][j], dp[i][j - 1]);
    std::string out;
    for (std::size_t i = a.size(), j = b.size(); i && j;) {
        if (a[i - 1] == b[j - 1]) { out += a[i - 1]; --i; --j; }
        else if (dp[i - 1][j] >= dp[i][j - 1]) --i;
        else --j;
    }
    std::reverse(out.begin(), out.end());
    return out;
}

int editDistance(const std::string& a, const std::string& b) {          // only two rows needed
    std::vector<int> prev(b.size() + 1), cur(b.size() + 1);
    for (std::size_t j = 0; j <= b.size(); ++j) prev[j] = static_cast<int>(j);
    for (std::size_t i = 1; i <= a.size(); ++i) {
        cur[0] = static_cast<int>(i);
        for (std::size_t j = 1; j <= b.size(); ++j)
            cur[j] = std::min({prev[j] + 1, cur[j - 1] + 1, prev[j - 1] + (a[i - 1] != b[j - 1])});
        std::swap(prev, cur);
    }
    return prev[b.size()];
}

std::size_t lisLength(const std::vector<int>& v) {                       // O(n log n) patience method
    std::vector<int> tails;
    for (int x : v) {
        auto it = std::lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x); else *it = x;
    }
    return tails.size();
}

int main() {
    std::cout << "LCS(\"KURUKSHETRA\", \"KARNATAKA\") = " << lcs("KURUKSHETRA", "KARNATAKA") << '\n';
    for (auto [a, b] : {std::pair<std::string, std::string>{"kitten", "sitting"}, {"transformer", "transistor"}, {"volt", "volt"}})
        std::cout << "edit distance " << a << " -> " << b << " = " << editDistance(a, b) << '\n';
    std::cout << "longest rising run of daily peaks (not necessarily adjacent): " << lisLength({52, 48, 55, 60, 47, 61, 58, 66, 70, 64}) << '\n';
}
```

## Practice

1. Count unique paths in an m × n grid with obstacles.
2. Solve the partition problem: can a set be split into two equal-sum halves?
3. Find the minimum cost to cut a rod into given pieces (rod cutting).
4. Print one longest increasing subsequence, not only its length.

---

[⬅ Day 113](../Day-113-Graph-Algorithms-BFS-DFS-Topological-Sort-Dijkstra-and-Union-Find/README.md) · [🏠 Home](../README.md) · [Day 115 ➡](../Day-115-Greedy-Algorithms-Two-Pointers-Sliding-Windows-and-Binary-Search-on-the-Answer/README.md)
