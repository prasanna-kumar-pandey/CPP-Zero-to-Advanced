// Day 102 · The Preprocessor: Macros, Conditional Compilation and Include Guards
// X-macros: one list that generates an enum, names and a table
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>

#define FAULT_LIST(X)            \
    X(OverVoltage, 101, "voltage above 253 V") \
    X(UnderVoltage, 102, "voltage below 207 V") \
    X(OverCurrent, 201, "current above rating") \
    X(EarthFault, 301, "leakage to earth")

enum class Fault {
#define AS_ENUM(name, code, text) name,
    FAULT_LIST(AS_ENUM)
#undef AS_ENUM
};

struct FaultInfo { const char* name; int code; const char* text; };
constexpr FaultInfo faultTable[] = {
#define AS_ROW(name, code, text) {#name, code, text},
    FAULT_LIST(AS_ROW)
#undef AS_ROW
};

int main() {
    for (const auto& f : faultTable) std::cout << f.code << "  " << f.name << " - " << f.text << '\n';
    Fault f = Fault::OverCurrent;
    std::cout << "lookup by enum: " << faultTable[static_cast<int>(f)].text << '\n';
}
