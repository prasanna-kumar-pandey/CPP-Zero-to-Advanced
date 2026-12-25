// Day 039 · Classic String Problems
// Anagrams, first unique character and run-length compression
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <array>
#include <cctype>
#include <iostream>
#include <string>

bool anagram(const std::string& a, const std::string& b) {
    std::array<int, 26> count{};
    for (char c : a) if (std::isalpha(static_cast<unsigned char>(c))) ++count[static_cast<std::size_t>(std::tolower(static_cast<unsigned char>(c)) - 'a')];
    for (char c : b) if (std::isalpha(static_cast<unsigned char>(c))) --count[static_cast<std::size_t>(std::tolower(static_cast<unsigned char>(c)) - 'a')];
    for (int x : count) if (x != 0) return false;
    return true;
}

char firstUnique(const std::string& s) {
    std::array<int, 256> count{};
    for (unsigned char c : s) ++count[c];
    for (unsigned char c : s) if (count[c] == 1) return static_cast<char>(c);
    return '-';
}

std::string compress(const std::string& s) {
    std::string out;
    for (std::size_t i = 0; i < s.size();) {
        std::size_t j = i;
        while (j < s.size() && s[j] == s[i]) ++j;
        out += s[i] + std::to_string(j - i);
        i = j;
    }
    return out.size() < s.size() ? out : s;
}

int main() {
    std::cout << std::boolalpha << "listen/silent " << anagram("listen", "silent") << ", Dormitory/Dirty room " << anagram("Dormitory", "Dirty room") << '\n';
    std::cout << "first unique in \"swiss cheese\": " << firstUnique("swiss cheese") << '\n';
    std::cout << "compress aaabbbbcdd -> " << compress("aaabbbbcdd") << ", abc -> " << compress("abc") << '\n';
}
