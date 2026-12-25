// Day 051 · static Members, Friends and Singletons
// static members: shared counters and factory functions
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <format>
#include <iostream>
#include <string>

class Ticket {
public:
    static Ticket issue(const std::string& passenger) { return Ticket(passenger); }   // static factory
    static int issued() { return issued_; }
    std::string text() const { return std::format("ticket #{} for {} at {}", number_, passenger_, counter); }
    static constexpr const char* counter = "Ambala Cantt";
private:
    explicit Ticket(std::string p) : passenger_(std::move(p)), number_(nextNumber_++) { ++issued_; }
    std::string passenger_;
    int number_;
    inline static int nextNumber_ = 1001;
    inline static int issued_ = 0;
};

int main() {
    std::cout << "issued: " << Ticket::issued() << '\n';
    auto a = Ticket::issue("Ritu"), b = Ticket::issue("Sameer"), c = Ticket::issue("Tanya");
    std::cout << a.text() << '\n' << b.text() << '\n' << c.text() << '\n';
    std::cout << "issued: " << Ticket::issued() << '\n';
}
