// Day 092 · Attributes, std::format, span and string_view Revisited
// Attributes in practice
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cstdlib>
#include <iostream>
#include <string>

[[nodiscard]] bool connect(const std::string& host) { return !host.empty(); }

[[deprecated("use readKwh() instead")]] int readUnits() { return 42; }
int readKwh() { return 42; }

[[noreturn]] void fatal(const std::string& msg) { std::cerr << "fatal: " << msg << '\n'; std::exit(3); }

struct Empty {};
struct WithPolicy { int value; [[no_unique_address]] Empty policy; };
struct WithoutAttr { int value; Empty policy; };

int classify(int code) {
    if (code == 0) [[likely]] return 0;
    else [[unlikely]] return 1;
}

int main() {
    if (!connect("scada.local")) fatal("no connection");
    // connect("x");        warning: ignoring return value marked nodiscard
    // readUnits();         warning: 'readUnits' is deprecated: use readKwh() instead
    [[maybe_unused]] int debugOnly = readKwh();
    std::cout << "sizeof with [[no_unique_address]]: " << sizeof(WithPolicy) << ", without: " << sizeof(WithoutAttr) << '\n';
    std::cout << "classify: " << classify(0) << classify(5) << '\n';
}
