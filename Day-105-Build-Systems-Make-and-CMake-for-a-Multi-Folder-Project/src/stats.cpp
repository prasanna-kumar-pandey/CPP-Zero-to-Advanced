// Day 105 · Build Systems: Make and CMake for a Multi-Folder Project — The library implementation
#include "stats.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <sstream>
#include <vector>

namespace stats {
double mean(std::span<const double> xs) {
    return xs.empty() ? 0 : std::accumulate(xs.begin(), xs.end(), 0.0) / static_cast<double>(xs.size());
}

double stddev(std::span<const double> xs) {
    double m = mean(xs), s = 0;
    for (double x : xs) s += (x - m) * (x - m);
    return xs.empty() ? 0 : std::sqrt(s / static_cast<double>(xs.size()));
}

double percentile(std::span<const double> xs, double p) {
    if (xs.empty()) return 0;
    std::vector<double> v(xs.begin(), xs.end());
    std::sort(v.begin(), v.end());
    double rank = p / 100 * static_cast<double>(v.size() - 1);
    auto lo = static_cast<std::size_t>(rank);
    std::size_t hi = std::min(lo + 1, v.size() - 1);
    return v[lo] + (v[hi] - v[lo]) * (rank - static_cast<double>(lo));
}

std::string summary(std::span<const double> xs) {
    std::ostringstream os;
    os << "n=" << xs.size() << " mean=" << mean(xs) << " sd=" << stddev(xs) << " p50=" << percentile(xs, 50) << " p95=" << percentile(xs, 95);
    return os.str();
}
}
