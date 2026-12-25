// Day 027 · Parameter Passing: By Value, By Reference, By const Reference and By Pointer
// Output parameters and optional pointer parameters
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <cmath>
#include <iostream>

bool solveQuadratic(double a, double b, double c, double& x1, double& x2) {   // reference "out" parameters
    double d = b * b - 4 * a * c;
    if (a == 0 || d < 0) return false;
    x1 = (-b + std::sqrt(d)) / (2 * a);
    x2 = (-b - std::sqrt(d)) / (2 * a);
    return true;
}

double average(const double* data, int n, double* maxOut = nullptr) {          // optional output through a pointer
    double sum = 0, mx = data[0];
    for (int i = 0; i < n; ++i) { sum += data[i]; mx = std::max(mx, data[i]); }
    if (maxOut) *maxOut = mx;
    return sum / n;
}

int main() {
    double r1, r2;
    if (solveQuadratic(1, -5, 6, r1, r2)) std::cout << "roots " << r1 << ", " << r2 << '\n';
    if (!solveQuadratic(1, 0, 4, r1, r2)) std::cout << "x^2 + 4 = 0 has no real roots\n";
    double loads[] = {42.5, 58.0, 61.2, 39.9};
    std::cout << "average " << average(loads, 4) << '\n';
    double peak = 0;
    std::cout << "average " << average(loads, 4, &peak) << ", peak " << peak << '\n';
}
