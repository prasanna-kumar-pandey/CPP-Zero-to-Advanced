// Day 005 · Building Blocks: Tokens, Keywords, Identifiers and Naming Conventions
// Literals of every kind
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>

int main() {
    using namespace std::string_literals;
    std::cout << 42 << ' ' << 052 << ' ' << 0x2A << ' ' << 0b101010 << "  (decimal, octal, hex, binary)\n";
    std::cout << 1'000'000 << "  (digit separators)\n";
    std::cout << 3.14 << ' ' << 2.5e3 << ' ' << 1.6e-19 << ' ' << 3.0f << "  (floating point)\n";
    std::cout << 'A' << ' ' << '\x41' << ' ' << static_cast<int>('A') << "  (characters)\n";
    std::cout << "C-string" << ' ' << "std::string"s.size() << "  (string literals; s suffix makes std::string)\n";
    std::cout << true << ' ' << false << ' ' << (nullptr == nullptr) << "  (bool and nullptr)\n";
    std::cout << sizeof(42) << ' ' << sizeof(42L) << ' ' << sizeof(42LL) << ' ' << sizeof(42u) << "  (sizes of int, long, long long, unsigned)\n";
}
