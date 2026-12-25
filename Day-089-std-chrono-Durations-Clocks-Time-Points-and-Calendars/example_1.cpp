// Day 089 · std::chrono: Durations, Clocks, Time Points and Calendars
// Durations, literals and duration_cast
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <chrono>
#include <iostream>

int main() {
    using namespace std::chrono;
    using namespace std::chrono_literals;
    auto shift = 8h + 30min;
    auto breakTime = 45min;
    auto work = shift - breakTime;
    std::cout << "work: " << duration_cast<minutes>(work).count() << " min = " << duration<double, std::ratio<3600>>(work).count() << " h\n";
    seconds s = 2h;                                            // fine: hours -> seconds loses nothing
    // hours h = 90min;                                        // error: would lose precision
    auto h = duration_cast<hours>(90min);                      // explicit, truncates
    std::cout << s.count() << " s, 90 min cast to hours = " << h.count() << " h\n";
    auto energy = 3.5 * 1h;                                    // duration<double, hours-ish>
    std::cout << "a 2 kW heater for " << duration<double, std::ratio<3600>>(energy).count() << " h uses " << 2.0 * duration<double, std::ratio<3600>>(energy).count() << " kWh\n";
    std::cout << "1 day has " << duration_cast<seconds>(days(1)).count() << " seconds\n";
}
