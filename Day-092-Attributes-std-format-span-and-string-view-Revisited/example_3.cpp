// Day 092 · Attributes, std::format, span and string_view Revisited
// span and string_view: one function for many kinds of data
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <array>
#include <iostream>
#include <numeric>
#include <span>
#include <string>
#include <string_view>
#include <vector>

double average(std::span<const double> s) { return s.empty() ? 0 : std::accumulate(s.begin(), s.end(), 0.0) / static_cast<double>(s.size()); }

void scale(std::span<double> s, double k) { for (double& x : s) x *= k; }        // writable span

std::string_view fieldN(std::string_view line, std::size_t n) {                     // no copies at all
    for (std::size_t i = 0; i < n; ++i) line.remove_prefix(line.find(',') + 1);
    return line.substr(0, line.find(','));
}

int main() {
    double raw[] = {1.0, 2.0, 3.0, 4.0};
    std::array<double, 3> arr{230, 231, 229};
    std::vector<double> vec{49.9, 50.0, 50.1, 50.2};
    std::cout << average(raw) << ' ' << average(arr) << ' ' << average(vec) << ' ' << average(std::span(vec).subspan(1, 2)) << '\n';
    scale(raw, 10);
    std::cout << "scaled C array: " << raw[0] << ' ' << raw[3] << '\n';
    std::string line = "EM-104,Sector 7,231.4,12.8,OK";
    std::cout << "field 1 = [" << fieldN(line, 1) << "], field 3 = [" << fieldN(line, 3) << "]\n";
}
