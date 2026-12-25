// Day 032 · Header Files and Multi-File Programs — The header with declarations
#pragma once
#include <string>
#include <vector>

namespace grid {

struct Reading {
    std::string meterId;
    double kwh;
};

double totalEnergy(const std::vector<Reading>& readings);
double peak(const std::vector<Reading>& readings);
std::string summary(const std::vector<Reading>& readings);

inline double kwhToMj(double kwh) { return kwh * 3.6; }    // small inline helper may live in the header

}  // namespace grid
