// Day 103 · Low-Level C++: Unions, Bit-Fields, volatile, Placement new and Alignment
// volatile registers, placement new and a static memory buffer
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <new>
#include <string>

std::uint32_t fakeHardware[2] = {0, 0};                         // stands in for memory-mapped registers

struct Uart {
    volatile std::uint32_t* status;
    volatile std::uint32_t* data;
    void send(char c) {
        while (*status & 1u) {}                                  // volatile: re-read every time (busy flag)
        *data = static_cast<std::uint32_t>(c);
    }
};

struct Sensor {
    std::string name;
    double value;
    Sensor(std::string n, double v) : name(std::move(n)), value(v) { std::cout << "  construct " << name << '\n'; }
    ~Sensor() { std::cout << "  destroy " << name << '\n'; }
};

int main() {
    Uart u{&fakeHardware[0], &fakeHardware[1]};
    u.send('K');
    std::cout << "data register holds '" << static_cast<char>(fakeHardware[1]) << "'\n";

    alignas(Sensor) std::byte buffer[sizeof(Sensor)];            // memory with no object in it yet (no heap)
    Sensor* s = new (buffer) Sensor("temp-1", 21.5);             // placement new: construct in that memory
    std::cout << "  " << s->name << " = " << s->value << ", stored at the buffer address: " << std::boolalpha << (static_cast<void*>(s) == static_cast<void*>(buffer)) << '\n';
    std::destroy_at(s);                                          // we must call the destructor ourselves
    std::cout << "alignof(Sensor) = " << alignof(Sensor) << ", alignof(double) = " << alignof(double) << '\n';
}
