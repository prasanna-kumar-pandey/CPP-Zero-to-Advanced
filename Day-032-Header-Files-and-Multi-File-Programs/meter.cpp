// Day 032 · Header Files and Multi-File Programs — The implementation
#include "meter.h"

#include <algorithm>
#include <format>

namespace grid {

double totalEnergy(const std::vector<Reading>& readings) {
    double sum = 0;
    for (const auto& r : readings) sum += r.kwh;
    return sum;
}

double peak(const std::vector<Reading>& readings) {
    double best = 0;
    for (const auto& r : readings) best = std::max(best, r.kwh);
    return best;
}

std::string summary(const std::vector<Reading>& readings) {
    return std::format("{} meters, total {:.1f} kWh ({:.1f} MJ), peak {:.1f} kWh",
                       readings.size(), totalEnergy(readings), kwhToMj(totalEnergy(readings)), peak(readings));
}

}  // namespace grid
