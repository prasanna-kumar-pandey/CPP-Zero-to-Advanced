// Day 031 · Lambdas: Anonymous Functions
// Captures: by value, by reference, init-capture and mutable
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <functional>
#include <iostream>

int main() {
    int total = 0, step = 5;
    auto addByRef = [&total](int x) { total += x; };          // modifies the outer variable
    auto copyStep = [step]() { return step * 2; };             // copy taken now
    step = 100;
    addByRef(10); addByRef(20);
    std::cout << "total " << total << ", copyStep() " << copyStep() << " (captured the old step)\n";

    auto counter = [n = 0]() mutable { return ++n; };          // the lambda owns its own n
    std::cout << counter() << ' ' << counter() << ' ' << counter() << '\n';

    std::function<double(double)> converter = [](double c) { return c * 9 / 5 + 32; };
    std::cout << "37 C = " << converter(37) << " F\n";
    converter = [](double km) { return km * 0.621371; };       // same std::function, new behaviour
    std::cout << "10 km = " << converter(10) << " miles\n";
}
