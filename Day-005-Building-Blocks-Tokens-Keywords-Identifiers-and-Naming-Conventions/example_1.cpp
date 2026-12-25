// Day 005 · Building Blocks: Tokens, Keywords, Identifiers and Naming Conventions
// Identifiers, keywords as values and the alternative operator spellings
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

int main() {
    int loadKw = 45;              // camelCase
    int load_kw = 50;             // snake_case: a DIFFERENT variable
    int LoadKw = 55;              // case matters: also different
    double _temp = 1.5;           // allowed, but leading underscores are best avoided
    std::cout << loadKw << ' ' << load_kw << ' ' << LoadKw << ' ' << _temp << '\n';

    bool overload = loadKw > 40 and not (load_kw < 10);   // alternative tokens: and, or, not
    std::cout << std::boolalpha << "overload: " << overload << '\n';
    // int class = 5;   error: 'class' is a keyword
    // int 2fast = 1;   error: identifiers cannot start with a digit
}
