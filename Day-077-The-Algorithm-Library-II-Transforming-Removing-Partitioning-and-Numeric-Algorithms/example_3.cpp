// Day 077 · The Algorithm Library II: Transforming, Removing, Partitioning and Numeric Algorithms
// Numeric algorithms: accumulate, inner_product, partial_sum and adjacent_difference
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <functional>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

int main() {
    std::vector<double> hourlyKwh{2.1, 1.8, 1.7, 2.5, 4.2, 6.8, 7.1, 5.9};
    double total = std::accumulate(hourlyKwh.begin(), hourlyKwh.end(), 0.0);
    double peak = std::accumulate(hourlyKwh.begin(), hourlyKwh.end(), 0.0, [](double a, double b) { return std::max(a, b); });
    std::cout << "total " << total << " kWh, peak " << peak << " kWh\n";
    std::vector<double> rate{4, 4, 4, 6.5, 6.5, 9.5, 9.5, 9.5};
    std::cout << "cost = sum(kWh x rate) = Rs " << std::inner_product(hourlyKwh.begin(), hourlyKwh.end(), rate.begin(), 0.0) << '\n';
    std::vector<double> cumulative(hourlyKwh.size());
    std::partial_sum(hourlyKwh.begin(), hourlyKwh.end(), cumulative.begin());
    std::cout << "cumulative:";
    for (double c : cumulative) std::cout << ' ' << c;
    std::vector<double> change(hourlyKwh.size());
    std::adjacent_difference(hourlyKwh.begin(), hourlyKwh.end(), change.begin());
    std::cout << "\nramp (change per hour):";
    for (std::size_t i = 1; i < change.size(); ++i) std::cout << ' ' << change[i];
    std::vector<std::string> parts{"micro", "grid", "controller"};
    std::cout << "\njoined: " << std::accumulate(std::next(parts.begin()), parts.end(), parts[0], [](std::string a, const std::string& b) { return a + "-" + b; }) << '\n';
    std::cout << "transform_reduce sum of squares: " << std::transform_reduce(hourlyKwh.begin(), hourlyKwh.end(), 0.0, std::plus<>(), [](double x) { return x * x; }) << '\n';
}
