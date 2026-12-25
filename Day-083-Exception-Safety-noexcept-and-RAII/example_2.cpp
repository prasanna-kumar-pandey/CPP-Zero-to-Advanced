// Day 083 · Exception Safety, noexcept and RAII
// The strong guarantee with copy-and-swap and commit-or-rollback
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class Schedule {
public:
    void addSlots(const std::vector<std::string>& newSlots) {
        std::vector<std::string> copy = slots_;               // 1. work on a copy (may throw: nothing changed yet)
        for (const auto& s : newSlots) {
            if (std::find(copy.begin(), copy.end(), s) != copy.end()) throw std::invalid_argument("slot " + s + " already booked");
            copy.push_back(s);
        }
        slots_.swap(copy);                                     // 2. commit with a no-throw swap
    }
    void print() const { for (const auto& s : slots_) std::cout << s << ' '; std::cout << '\n'; }
private:
    std::vector<std::string> slots_{"09:00", "10:00"};
};

int main() {
    Schedule s;
    s.addSlots({"11:00", "12:00"});
    s.print();
    try { s.addSlots({"13:00", "10:00", "14:00"}); }           // fails halfway
    catch (const std::exception& e) { std::cout << "error: " << e.what() << '\n'; }
    std::cout << "unchanged after failure: ";
    s.print();
}
