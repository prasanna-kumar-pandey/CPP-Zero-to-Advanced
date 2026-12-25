// Day 114 · Dynamic Programming
// Longest common subsequence, edit distance and longest increasing subsequence
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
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
