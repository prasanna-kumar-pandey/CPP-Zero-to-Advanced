// Day 065 · Template Specialization and Non-Type Template Parameters
// Non-type parameters: fixed-point numbers and compile-time units
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cstdint>
#include <iostream>

template <int FractionBits>
class Fixed {                                          // fixed-point arithmetic as used on small microcontrollers
public:
    static Fixed from(double v) { Fixed f; f.raw_ = static_cast<std::int32_t>(v * (1 << FractionBits)); return f; }
    double value() const { return static_cast<double>(raw_) / (1 << FractionBits); }
    Fixed operator*(Fixed o) const { Fixed f; f.raw_ = static_cast<std::int32_t>((static_cast<std::int64_t>(raw_) * o.raw_) >> FractionBits); return f; }
    Fixed operator+(Fixed o) const { Fixed f; f.raw_ = raw_ + o.raw_; return f; }
private:
    std::int32_t raw_ = 0;
};

template <double Factor>
double convert(double v) { return v * Factor; }          // C++20: floating-point template argument

int main() {
    using Q16 = Fixed<16>;
    auto v = Q16::from(230.5), i = Q16::from(12.25);
    std::cout << "fixed-point P = " << (v * i).value() << " W (exact " << 230.5 * 12.25 << ")\n";
    auto coarse = Fixed<4>::from(3.14159);
    std::cout << "with only 4 fraction bits pi = " << coarse.value() << '\n';
    std::cout << "100 km = " << convert<0.621371>(100) << " miles, 5 kWh = " << convert<3.6>(5) << " MJ\n";
}
