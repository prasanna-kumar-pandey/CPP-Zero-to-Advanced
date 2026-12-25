// Day 053 · Operator Overloading II: Streams, Subscript, Call, Increment and Conversions
// Stream operators for a Date class
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iomanip>
#include <iostream>
#include <sstream>

class Date {
public:
    Date(int d = 1, int m = 1, int y = 2026) : d_(d), m_(m), y_(y) {}
    friend std::ostream& operator<<(std::ostream& os, const Date& dt) {
        return os << std::setfill('0') << std::setw(2) << dt.d_ << '-' << std::setw(2) << dt.m_ << '-' << dt.y_ << std::setfill(' ');
    }
    friend std::istream& operator>>(std::istream& is, Date& dt) {
        char a, b;
        int d, m, y;
        if (is >> d >> a >> m >> b >> y && a == '-' && b == '-' && m >= 1 && m <= 12 && d >= 1 && d <= 31) dt = Date(d, m, y);
        else is.setstate(std::ios::failbit);               // report bad input like built-in types do
        return is;
    }
private:
    int d_, m_, y_;
};

int main() {
    Date exam(14, 12, 2026);
    std::cout << "exam on " << exam << '\n';
    std::istringstream in("26-01-2027 31-13-2027");
    Date a, b;
    if (in >> a) std::cout << "read " << a << '\n';
    if (!(in >> b)) std::cout << "second date rejected (month 13)\n";
}
