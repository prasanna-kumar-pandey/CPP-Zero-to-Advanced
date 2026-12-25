// Day 005 · Building Blocks: Tokens, Keywords, Identifiers and Naming Conventions
// A neatly formatted program following a style guide
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>

namespace {

constexpr double kNominalVoltage = 230.0;   // constants: kPascalCase
constexpr double kTolerance = 0.10;

bool isVoltageOk(double volts) {            // functions: camelCase verbs
    const double deviation = (volts - kNominalVoltage) / kNominalVoltage;
    return deviation <= kTolerance && deviation >= -kTolerance;
}

}  // namespace

int main() {
    const double readings[] = {229.5, 255.0, 198.0, 241.3};
    for (double v : readings)
        std::cout << v << " V -> " << (isVoltageOk(v) ? "OK" : "OUT OF RANGE") << '\n';
}
