// Day 105 · Build Systems: Make and CMake for a Multi-Folder Project — The library header
#pragma once
#include <span>
#include <string>

namespace stats {
double mean(std::span<const double> xs);
double stddev(std::span<const double> xs);
double percentile(std::span<const double> xs, double p);   // p in [0, 100]
std::string summary(std::span<const double> xs);
}
