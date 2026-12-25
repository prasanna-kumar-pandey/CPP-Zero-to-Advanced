// Day 039 · Classic String Problems
// Sliding window and longest common prefix
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <array>
#include <iostream>
#include <string>
#include <vector>

std::string longestUnique(const std::string& s) {
    std::array<int, 256> last;
    last.fill(-1);
    int start = 0, bestStart = 0, bestLen = 0;
    for (int i = 0; i < static_cast<int>(s.size()); ++i) {
        auto c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
        if (last[c] >= start) start = last[c] + 1;
        last[c] = i;
        if (i - start + 1 > bestLen) { bestLen = i - start + 1; bestStart = start; }
    }
    return s.substr(static_cast<std::size_t>(bestStart), static_cast<std::size_t>(bestLen));
}

std::string commonPrefix(const std::vector<std::string>& w) {
    for (std::size_t i = 0; i < w[0].size(); ++i)
        for (const auto& s : w)
            if (i >= s.size() || s[i] != w[0][i]) return w[0].substr(0, i);
    return w[0];
}

int main() {
    for (std::string s : {"abcabcbb", "bbbbb", "pwwkew", "kurukshetra"}) std::cout << s << " -> " << longestUnique(s) << '\n';
    std::cout << "common prefix: " << commonPrefix({"transformer", "transmission", "transistor", "transit"}) << '\n';
}
