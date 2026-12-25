// Day 083 · Exception Safety, noexcept and RAII
// Leaky code vs RAII code under exceptions
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <memory>
#include <stdexcept>

struct Buffer {
    explicit Buffer(int id) : id_(id) { std::cout << "  allocate buffer " << id_ << '\n'; }
    ~Buffer() { std::cout << "  free buffer " << id_ << '\n'; }
    int id_;
};

void process(bool fail) { if (fail) throw std::runtime_error("processing failed"); }

void rawVersion() {
    Buffer* b = new Buffer(1);
    try { process(true); }
    catch (...) { delete b; throw; }    // easy to forget; gets ugly with several resources
    delete b;
}

void raiiVersion() {
    auto b = std::make_unique<Buffer>(2);  // freed automatically whatever happens
    auto c = std::make_unique<Buffer>(3);
    process(true);
}

int main() {
    try { rawVersion(); } catch (const std::exception& e) { std::cout << "raw: " << e.what() << '\n'; }
    try { raiiVersion(); } catch (const std::exception& e) { std::cout << "raii: " << e.what() << '\n'; }
}
