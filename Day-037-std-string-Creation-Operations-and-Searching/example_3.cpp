// Day 037 · std::string: Creation, Operations and Searching
// Editing strings: insert, erase, resize and a word-capitaliser
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <cctype>
#include <iostream>
#include <string>

std::string titleCase(std::string s) {
    bool start = true;
    for (char& c : s) {
        auto u = static_cast<unsigned char>(c);
        c = static_cast<char>(start ? std::toupper(u) : std::tolower(u));
        start = c == ' ';
    }
    return s;
}

int main() {
    std::string s = "Hello World";
    s.insert(5, ",");
    s.insert(s.size(), "!!!");
    std::cout << s << '\n';
    s.erase(s.size() - 2);
    s.erase(0, 7);
    std::cout << s << '\n';
    s.resize(3);
    std::cout << "resize(3): " << s << '\n';
    std::cout << titleCase("micro-grid ENERGY management system") << '\n';
    std::string number = "1234567";
    for (int i = static_cast<int>(number.size()) - 3; i > 0; i -= 3) number.insert(static_cast<std::size_t>(i), ",");
    std::cout << "with commas: " << number << '\n';
}
