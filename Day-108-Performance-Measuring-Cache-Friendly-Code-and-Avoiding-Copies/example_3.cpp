// Day 108 · Performance: Measuring, Cache-Friendly Code and Avoiding Copies
// Array of structs vs struct of arrays, and hoisting allocations out of loops
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <chrono>
#include <iostream>
#include <string>
#include <vector>

struct ParticleAoS { double x, y, z, vx, vy, vz, mass; int id; char tag[32]; };
struct ParticlesSoA { std::vector<double> x, vx; };

int main() {
    const std::size_t n = 1'000'000;
    std::vector<ParticleAoS> aos(n, ParticleAoS{0, 0, 0, 1, 0, 0, 1, 0, {}});
    ParticlesSoA soa{std::vector<double>(n, 0.0), std::vector<double>(n, 1.0)};
    auto t0 = std::chrono::steady_clock::now();
    for (auto& p : aos) p.x += p.vx * 0.01;              // loads the whole 96-byte struct for 2 doubles
    auto t1 = std::chrono::steady_clock::now();
    for (std::size_t i = 0; i < n; ++i) soa.x[i] += soa.vx[i] * 0.01;   // only the data that is needed
    auto t2 = std::chrono::steady_clock::now();
    std::cout << "sizeof(ParticleAoS) = " << sizeof(ParticleAoS) << " bytes\n";
    std::cout << "struct-of-arrays update faster: " << std::boolalpha << ((t2 - t1) < (t1 - t0)) << '\n';
    std::string line;                                    // reused buffer: allocated once, not 100000 times
    std::size_t total = 0;
    for (int i = 0; i < 100'000; ++i) {
        line.clear();
        line += "row ";
        line += std::to_string(i);
        total += line.size();
    }
    std::cout << "built 100000 lines with one buffer, total length " << total << '\n';
}
