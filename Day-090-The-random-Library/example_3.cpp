// Day 090 · The random Library
// Weighted choice, shuffle and sample: a quiz generator
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <iostream>
#include <iterator>
#include <random>
#include <string>
#include <vector>

int main() {
    std::mt19937 gen(11);
    std::vector<std::string> questions{"Ohm's law", "Kirchhoff", "Thevenin", "Norton", "Superposition", "Max power", "RLC resonance", "Three phase"};
    std::shuffle(questions.begin(), questions.end(), gen);
    std::cout << "shuffled order:";
    for (const auto& q : questions) std::cout << " [" << q << ']';
    std::vector<std::string> paper;
    std::sample(questions.begin(), questions.end(), std::back_inserter(paper), 3, gen);
    std::cout << "\n3 random questions:";
    for (const auto& q : paper) std::cout << " [" << q << ']';
    std::discrete_distribution<int> difficulty({60, 30, 10});        // easy 60%, medium 30%, hard 10%
    int count[3]{};
    for (int i = 0; i < 1000; ++i) ++count[difficulty(gen)];
    std::cout << "\neasy/medium/hard out of 1000: " << count[0] << '/' << count[1] << '/' << count[2] << '\n';
}
