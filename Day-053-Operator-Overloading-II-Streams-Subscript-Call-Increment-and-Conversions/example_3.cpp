// Day 053 · Operator Overloading II: Streams, Subscript, Call, Increment and Conversions
// Increment operators and std::formatter for a custom type
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <format>
#include <iostream>

class Time {
public:
    Time(int h, int m) : minutes_(h * 60 + m) {}
    Time& operator++() { minutes_ = (minutes_ + 1) % 1440; return *this; }     // prefix: change, return *this
    Time operator++(int) { Time old = *this; ++*this; return old; }             // postfix: return the old value
    Time& operator+=(int m) { minutes_ = ((minutes_ + m) % 1440 + 1440) % 1440; return *this; }
    int hour() const { return minutes_ / 60; }
    int minute() const { return minutes_ % 60; }
private:
    int minutes_;
};

template <>
struct std::formatter<Time> : std::formatter<std::string> {
    auto format(const Time& t, std::format_context& ctx) const {
        return std::formatter<std::string>::format(std::format("{:02}:{:02}", t.hour(), t.minute()), ctx);
    }
};

int main() {
    Time t(23, 58);
    Time before = t++;
    std::cout << std::format("postfix returned {}, now {}\n", before, t);
    ++t;
    std::cout << std::format("after prefix {}\n", t);
    t += 125;
    std::cout << std::format("plus 125 minutes {:>8}|\n", t);
}
