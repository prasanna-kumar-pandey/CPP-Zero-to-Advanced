// Day 064 · Class Templates, CTAD and Member Templates
// A Pair-like template with CTAD, a member template and an alias template
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>
#include <vector>

template <typename K, typename V>
struct Entry {
    K key;
    V value;
    Entry(K k, V v) : key(std::move(k)), value(std::move(v)) {}
    template <typename F>
    auto mapValue(F f) const { return Entry<K, decltype(f(value))>(key, f(value)); }    // member template
};

template <typename T>
using Matrix = std::vector<std::vector<T>>;               // alias template

int main() {
    Entry e{std::string("EM-7"), 1520.5};                // CTAD: Entry<std::string, double>
    auto inMJ = e.mapValue([](double kwh) { return kwh * 3.6; });
    auto asText = e.mapValue([](double kwh) { return std::to_string(static_cast<int>(kwh)) + " kWh"; });
    std::cout << e.key << ": " << e.value << " kWh = " << inMJ.value << " MJ, \"" << asText.value << "\"\n";
    Matrix<int> m(2, std::vector<int>(3, 7));
    std::vector v{1.5, 2.5};                              // CTAD with standard containers
    std::cout << "matrix " << m.size() << "x" << m[0].size() << ", v holds " << v.size() << " doubles\n";
}
