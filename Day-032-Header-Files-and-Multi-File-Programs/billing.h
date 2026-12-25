// Day 032 · Header Files and Multi-File Programs — A second module for billing
#pragma once
#include <vector>
#include "meter.h"

namespace billing {
double billFor(double kwh);
double totalBilling(const std::vector<grid::Reading>& readings);
}
