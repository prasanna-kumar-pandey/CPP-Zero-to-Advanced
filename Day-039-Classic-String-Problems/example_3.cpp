// Day 039 · Classic String Problems
// Reversing words and the longest palindromic substring
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::string reverseWords(const std::string& s) {
    std::istringstream in(s);
    std::vector<std::string> words;
    for (std::string w; in >> w;) words.push_back(w);
    std::reverse(words.begin(), words.end());
    std::string out;
    for (std::size_t i = 0; i < words.size(); ++i) out += (i ? " " : "") + words[i];
    return out;
}

std::string longestPalindrome(const std::string& s) {
    std::size_t bestL = 0, bestLen = s.empty() ? 0 : 1;
    for (std::size_t c = 0; c < s.size(); ++c)
        for (std::size_t odd = 0; odd < 2; ++odd) {
            std::size_t l = c, r = c + odd;
            while (r < s.size() && s[l] == s[r]) {
                if (r - l + 1 > bestLen) { bestLen = r - l + 1; bestL = l; }
                if (l == 0) break;
                --l; ++r;
            }
        }
    return s.substr(bestL, bestLen);
}

int main() {
    std::cout << reverseWords("  C++  gives you   power and control ") << '\n';
    for (std::string s : {"babad", "forgeeksskeegfor", "abacdfgdcaba"}) std::cout << s << " -> " << longestPalindrome(s) << '\n';
}
