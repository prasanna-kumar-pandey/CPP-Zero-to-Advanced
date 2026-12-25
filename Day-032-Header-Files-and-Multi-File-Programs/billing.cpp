// Day 032 · Header Files and Multi-File Programs — Billing implementation
#include "billing.h"

namespace billing {

double billFor(double kwh) { return kwh <= 100 ? kwh * 3 : 300 + (kwh - 100) * 6.5; }

double totalBilling(const std::vector<grid::Reading>& readings) {
    double sum = 0;
    for (const auto& r : readings) sum += billFor(r.kwh);
    return sum;
}

}  // namespace billing
