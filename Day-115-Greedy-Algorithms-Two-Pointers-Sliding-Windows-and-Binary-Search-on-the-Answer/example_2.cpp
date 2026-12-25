// Day 115 · Greedy Algorithms, Two Pointers, Sliding Windows and Binary Search on the Answer
// Two pointers and sliding window problems
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
    std::vector<int> sorted{1, 3, 4, 6, 8, 11, 14};
    for (std::size_t i = 0, j = sorted.size() - 1; i < j;) {
        int s = sorted[i] + sorted[j];
        if (s == 15) { std::cout << "pair summing to 15: " << sorted[i] << " + " << sorted[j] << '\n'; break; }
        s < 15 ? ++i : --j;
    }
    std::string s = "abcabcbbmicrogrid";
    std::unordered_map<char, std::size_t> last;
    std::size_t best = 0, start = 0, bestStart = 0;
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (auto it = last.find(s[i]); it != last.end() && it->second >= start) start = it->second + 1;
        last[s[i]] = i;
        if (i - start + 1 > best) { best = i - start + 1; bestStart = start; }
    }
    std::cout << "longest substring without repeats: \"" << s.substr(bestStart, best) << "\" (" << best << ")\n";
    std::vector<int> kw{2, 1, 5, 1, 3, 2, 7, 1, 4};
    int window = 3, sum = 0, maxSum = 0;
    std::size_t at = 0;
    for (std::size_t i = 0; i < kw.size(); ++i) {
        sum += kw[i];
        if (i >= static_cast<std::size_t>(window)) sum -= kw[i - static_cast<std::size_t>(window)];
        if (i + 1 >= static_cast<std::size_t>(window) && sum > maxSum) { maxSum = sum; at = i + 1 - static_cast<std::size_t>(window); }
    }
    std::cout << "busiest 3 hours start at hour " << at << " with " << maxSum << " kWh\n";
}
