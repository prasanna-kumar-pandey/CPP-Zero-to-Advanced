// Day 019 · The switch Statement and [[fallthrough]]
// switch on an enum class with an initializer
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <string>

enum class Relay { Idle, Pickup, Trip, Lockout };

Relay next(Relay r, double currentPu) {
    switch (r) {                                  // every enumerator handled: -Wswitch keeps us honest
        case Relay::Idle: return currentPu > 1.2 ? Relay::Pickup : Relay::Idle;
        case Relay::Pickup: return currentPu > 1.2 ? Relay::Trip : Relay::Idle;
        case Relay::Trip: return Relay::Lockout;
        case Relay::Lockout: return Relay::Lockout;
    }
    return r;
}

std::string name(Relay r) {
    switch (r) {
        case Relay::Idle: return "IDLE";
        case Relay::Pickup: return "PICKUP";
        case Relay::Trip: return "TRIP";
        case Relay::Lockout: return "LOCKOUT";
    }
    return "?";
}

int main() {
    Relay r = Relay::Idle;
    for (double i : {0.8, 1.5, 0.9, 1.6, 1.7, 0.5}) {
        r = next(r, i);
        std::cout << "current " << i << " pu -> " << name(r) << '\n';
    }
    switch (int code = static_cast<int>(r); code) {     // switch with initializer
        case 3: std::cout << "code 3: send a crew\n"; break;
        default: std::cout << "code " << code << '\n';
    }
}
