# Day 094 · Modern C++ Practice Day: A Meter Data Pipeline

_Modern C++ Features_

Combine what you learned in Levels 8–12 in one program:
1. Generate a day of 15-minute meter readings with `<random>` and save them to CSV.
2. Read them back with `fstream` + `getline`, return `std::expected`/`optional` for bad lines.
3. Use STL algorithms and views for statistics (peak, average, energy).
4. Format a report with `std::format` and save it with `std::filesystem` into a dated folder.

## Examples

### Example 1: A complete meter data pipeline  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <numeric>
#include <optional>
#include <random>
#include <ranges>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct Reading { int slot; double kw; };

void generate(const fs::path& file) {
    std::mt19937 gen(29);
    std::normal_distribution<double> noise(0, 0.3);
    std::ofstream out(file);
    out << "slot,kw\n";
    for (int s = 0; s < 96; ++s) {                                     // 96 slots of 15 minutes
        double hour = s / 4.0;
        double base = 1.0 + 2.5 * std::exp(-(hour - 19) * (hour - 19) / 6) + 1.2 * std::exp(-(hour - 8) * (hour - 8) / 3);
        if (s == 40) out << s << ",ERR\n";                             // a corrupted line
        else out << s << ',' << std::max(0.0, base + noise(gen)) << '\n';
    }
}

std::optional<Reading> parse(const std::string& line) {
    std::istringstream ss(line);
    std::string a, b;
    if (!std::getline(ss, a, ',') || !std::getline(ss, b)) return std::nullopt;
    try { return Reading{std::stoi(a), std::stod(b)}; } catch (const std::exception&) { return std::nullopt; }
}

int main() {
    fs::path dir = fs::path("reports") / "2026-11-29";
    fs::create_directories(dir);
    generate(dir / "meter.csv");
    std::ifstream in(dir / "meter.csv");
    std::string line;
    std::getline(in, line);
    std::vector<Reading> data;
    int bad = 0;
    while (std::getline(in, line)) { if (auto r = parse(line)) data.push_back(*r); else ++bad; }
    auto kw = data | std::views::transform(&Reading::kw);
    double energy = std::accumulate(kw.begin(), kw.end(), 0.0) * 0.25;   // kW x 0.25 h
    auto peak = std::ranges::max_element(data, {}, &Reading::kw);
    auto eveningSlots = data | std::views::filter([](const Reading& r) { return r.slot >= 72 && r.slot < 88; });
    double evening = 0;
    for (const auto& r : eveningSlots) evening += r.kw * 0.25;
    std::ostringstream report;
    report << std::format("{:-^40}\n", " DAILY METER REPORT ");
    report << std::format("{:<26}{:>14}\n", "valid readings", data.size());
    report << std::format("{:<26}{:>14}\n", "rejected lines", bad);
    report << std::format("{:<26}{:>11.2f} kWh\n", "energy", energy);
    report << std::format("{:<26}{:>12.2f} kW\n", "peak demand", peak->kw);
    report << std::format("{:<26}{:>8}:{:02}\n", "peak time", peak->slot / 4, peak->slot % 4 * 15);
    report << std::format("{:<26}{:>13.1f}%\n", "share 18:00-22:00", 100 * evening / energy);
    std::ofstream(dir / "report.txt") << report.str();
    std::cout << report.str() << "saved to " << (dir / "report.txt").generic_string() << " (" << fs::file_size(dir / "report.txt") << " bytes)\n";
    fs::remove_all("reports");
}
```

## Practice

1. Add a time-of-day tariff and compute the daily bill.
2. Detect slots where the load jumps by more than 1 kW from the previous slot.
3. Generate a week of data, one file per day, and summarise all of them.
4. Return `std::expected<Reading, std::string>` from `parse` with a reason for each rejected line.

---

[⬅ Day 093](../Day-093-C-20-and-C-23-Tour-Three-Way-Comparison-Designated-Initializers-Coroutines-and-Modules/README.md) · [🏠 Home](../README.md) · [Day 095 ➡](../Day-095-Threads-std-thread-std-jthread-and-Passing-Arguments/README.md)
