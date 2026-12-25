// Day 118 · Coding Problems I: Arrays, Strings, Bits and Math
// Strings: palindromes, anagrams, reverse words and string compression
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <array>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

bool isPalindrome(const std::string& s) {                     // ignore case and non-letters
    std::size_t i = 0, j = s.size();
    while (i < j) {
        if (!std::isalnum(static_cast<unsigned char>(s[i]))) { ++i; continue; }
        if (!std::isalnum(static_cast<unsigned char>(s[j - 1]))) { --j; continue; }
        if (std::tolower(static_cast<unsigned char>(s[i])) != std::tolower(static_cast<unsigned char>(s[j - 1]))) return false;
        ++i; --j;
    }
    return true;
}

bool anagrams(const std::string& a, const std::string& b) {
    std::array<int, 26> c{};
    for (char x : a) if (std::isalpha(static_cast<unsigned char>(x))) ++c[static_cast<std::size_t>(std::tolower(static_cast<unsigned char>(x)) - 'a')];
    for (char x : b) if (std::isalpha(static_cast<unsigned char>(x))) --c[static_cast<std::size_t>(std::tolower(static_cast<unsigned char>(x)) - 'a')];
    return std::all_of(c.begin(), c.end(), [](int n) { return n == 0; });
}

std::string reverseWords(const std::string& s) {
    std::istringstream in(s);
    std::vector<std::string> w;
    for (std::string x; in >> x;) w.push_back(x);
    std::string out;
    for (auto it = w.rbegin(); it != w.rend(); ++it) out += (out.empty() ? "" : " ") + *it;
    return out;
}

std::string compress(const std::string& s) {                  // aaabcc -> a3b1c2, only if shorter
    std::string out;
    for (std::size_t i = 0; i < s.size();) {
        std::size_t j = i;
        while (j < s.size() && s[j] == s[i]) ++j;
        out += s[i];
        out += std::to_string(j - i);
        i = j;
    }
    return out.size() < s.size() ? out : s;
}

int main() {
    std::cout << std::boolalpha << isPalindrome("A man, a plan, a canal: Panama") << ' ' << isPalindrome("Kurukshetra") << '\n';
    std::cout << anagrams("Listen", "Silent") << ' ' << anagrams("Dormitory", "dirty room") << ' ' << anagrams("volt", "watt") << '\n';
    std::cout << reverseWords("  power flows   from source to load ") << '\n';
    std::cout << compress("aaaabbbccddddd") << ' ' << compress("abc") << '\n';
}
