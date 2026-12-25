// Day 038 · string_view, Characters and String Streams
// Character classification: a password strength checker
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cctype>
#include <format>
#include <iostream>
#include <string>

std::string check(const std::string& pw) {
    int up = 0, low = 0, dig = 0, sym = 0;
    for (char ch : pw) {
        auto c = static_cast<unsigned char>(ch);
        if (std::isupper(c)) ++up;
        else if (std::islower(c)) ++low;
        else if (std::isdigit(c)) ++dig;
        else if (!std::isspace(c)) ++sym;
    }
    int score = (pw.size() >= 8) + (up > 0) + (low > 0) + (dig > 0) + (sym > 0);
    return std::format("{:<14} U{} L{} D{} S{} -> {}", pw, up, low, dig, sym, score == 5 ? "STRONG" : score >= 3 ? "MEDIUM" : "WEAK");
}

int main() {
    for (std::string pw : {"abc", "password123", "Grid@2026", "NITK#ee77"}) std::cout << check(pw) << '\n';
    std::string text = "Attack at Dawn";
    for (char& c : text) {
        auto u = static_cast<unsigned char>(c);
        if (std::isalpha(u)) { char base = std::isupper(u) ? 'A' : 'a'; c = static_cast<char>(base + (c - base + 13) % 26); }
    }
    std::cout << "ROT13: " << text << '\n';
}
