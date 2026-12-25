// Day 103 · Low-Level C++: Unions, Bit-Fields, volatile, Placement new and Alignment
// Unions, a tagged union and safe type punning with memcpy and bit_cast
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <bit>
#include <cstdint>
#include <cstring>
#include <iostream>

union Value {                                       // all members share 8 bytes
    std::int64_t i;
    double d;
};

struct Tagged {
    enum class Kind { Int, Real } kind;
    Value v;
};

void print(const Tagged& t) {
    if (t.kind == Tagged::Kind::Int) std::cout << "int " << t.v.i << '\n';
    else std::cout << "real " << t.v.d << '\n';      // read only the member that was written
}

int main() {
    std::cout << "sizeof(Value) = " << sizeof(Value) << '\n';
    Tagged a{Tagged::Kind::Int, {.i = 42}};
    Tagged b{Tagged::Kind::Real, {.d = 230.5}};
    print(a);
    print(b);
    float f = 1.0f;
    std::uint32_t bits1;
    std::memcpy(&bits1, &f, sizeof f);               // classic safe punning
    auto bits2 = std::bit_cast<std::uint32_t>(f);    // C++20
    std::cout << std::hex << "1.0f as bits: 0x" << bits1 << " = 0x" << bits2 << std::dec << '\n';
}
