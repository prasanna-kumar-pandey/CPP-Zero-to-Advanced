// Day 059 · Multiple Inheritance, the Diamond and Virtual Inheritance
// The diamond without and with virtual inheritance
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>

namespace plain {
struct Device { std::string id = "dev"; };
struct Meter : Device {};
struct NetworkDevice : Device {};
struct SmartMeter : Meter, NetworkDevice {};
}

namespace fixed {
struct Device {
    std::string id;
    explicit Device(std::string i) : id(std::move(i)) { std::cout << "  Device(" << id << ") constructed once\n"; }
};
struct Meter : virtual Device { Meter() : Device("never used") {} double kwh = 0; };
struct NetworkDevice : virtual Device { NetworkDevice() : Device("never used") {} std::string ip = "10.0.0.7"; };
struct SmartMeter : Meter, NetworkDevice { SmartMeter() : Device("SM-42") {} };    // the most derived class builds the virtual base
}

int main() {
    plain::SmartMeter a;
    a.Meter::id = "as meter";
    a.NetworkDevice::id = "as network device";                 // two separate copies
    std::cout << "plain: sizeof " << sizeof(a) << ", ids: " << a.Meter::id << " / " << a.NetworkDevice::id << '\n';
    // std::cout << a.id;   error: request for member 'id' is ambiguous
    fixed::SmartMeter b;
    std::cout << "virtual: one id = " << b.id << ", ip " << b.ip << '\n';
}
