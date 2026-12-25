// Day 087 · String Streams, CSV Processing and Stream Manipulators
// Custom operator<< and operator>> with error checking
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <sstream>
#include <string>

struct Complex { double re = 0, im = 0; };

std::ostream& operator<<(std::ostream& os, const Complex& z) { return os << '(' << z.re << (z.im < 0 ? " - j" : " + j") << (z.im < 0 ? -z.im : z.im) << ')'; }

std::istream& operator>>(std::istream& is, Complex& z) {        // format: re,im
    double re, im;
    char comma;
    if (is >> re >> comma >> im && comma == ',') z = {re, im};
    else is.setstate(std::ios::failbit);                         // signal bad input like the standard types do
    return is;
}

int main() {
    std::istringstream in("3,4  -1.5,2  oops  5,-12");
    Complex z;
    while (true) {
        if (in >> z) std::cout << "read " << z << '\n';
        else if (in.eof()) break;
        else { in.clear(); std::string junk; in >> junk; std::cout << "bad token '" << junk << "'\n"; }
    }
}
