// Day 081 · Exceptions: throw, try, catch and Stack Unwinding
// Rethrowing, catch(...) and translating errors between layers
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <stdexcept>
#include <string>

void readSensor(int id) {
    if (id == 3) throw 42;                                           // legacy code throwing an int (bad practice)
    if (id == 4) throw std::runtime_error("CRC mismatch on sensor 4");
}

void pollAll() {
    for (int id = 1; id <= 5; ++id) {
        try {
            readSensor(id);
            std::cout << "sensor " << id << " ok\n";
        } catch (const std::runtime_error& e) {
            std::cout << "sensor " << id << " logged and rethrown: " << e.what() << '\n';
            throw;                                                    // same exception object goes up
        } catch (...) {
            std::cout << "sensor " << id << " threw something unknown, converting\n";
        }
    }
}

int main() {
    try {
        pollAll();
    } catch (const std::exception& e) {
        std::cout << "main: polling stopped -> " << e.what() << '\n';
    }
}
