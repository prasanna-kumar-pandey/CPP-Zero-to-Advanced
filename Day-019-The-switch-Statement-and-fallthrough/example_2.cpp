// Day 019 · The switch Statement and [[fallthrough]]
// Intentional fall-through with [[fallthrough]]
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>

void startSequence(int fromStage) {
    std::cout << "starting from stage " << fromStage << ":";
    switch (fromStage) {
        case 1: std::cout << " precharge";   [[fallthrough]];
        case 2: std::cout << " close-main";  [[fallthrough]];
        case 3: std::cout << " sync-grid";   [[fallthrough]];
        case 4: std::cout << " ramp-power";  break;
        default: std::cout << " invalid stage";
    }
    std::cout << '\n';
}

int main() {
    for (int s = 1; s <= 5; ++s) startSequence(s);
}
