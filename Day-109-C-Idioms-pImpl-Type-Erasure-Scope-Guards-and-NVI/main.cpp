// Day 109 · C++ Idioms: pImpl, Type Erasure, Scope Guards and NVI
// pImpl: using the class
// Compile: g++ main.cpp inverter.cpp -o inverter
#include <iostream>

#include "inverter.h"

int main() {
    Inverter inv("SunVolt-5K");
    inv.setPower(3.2);
    inv.setPower(7.0);                             // clamped to the rating
    std::cout << inv.status() << '\n';
    Inverter moved = std::move(inv);
    std::cout << "after move: " << moved.status() << '\n';
}
