// Day 025 · Practice Day: Loop-Based Games and Simulations
// On/off temperature control with hysteresis
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <format>
#include <iostream>

int main() {
    double temp = 18.0, setPoint = 22.0, band = 1.0;
    bool heater = false;
    int switches = 0;
    for (int minute = 0; minute <= 90; ++minute) {
        bool before = heater;
        if (temp < setPoint - band) heater = true;           // switch on below 21
        else if (temp > setPoint + band) heater = false;     // switch off above 23
        if (heater != before) ++switches;
        temp += heater ? 0.25 : -0.12;                        // simple room model
        temp += (15.0 - temp) * 0.004;                        // heat loss to outside (15 C)
        if (minute % 10 == 0) std::cout << std::format("t={:2} min  T={:5.2f} C  heater {}\n", minute, temp, heater ? "ON " : "off");
    }
    std::cout << "heater switched " << switches << " times (the 2 C band prevents rapid switching)\n";
}
