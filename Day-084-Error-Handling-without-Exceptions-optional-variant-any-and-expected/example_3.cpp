// Day 084 · Error Handling without Exceptions: optional, variant, any and expected
// std::expected (C++23): a value or the reason it failed
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
// Std: c++23
#include <expected>
#include <iostream>
#include <string>

enum class ParseError { Empty, NotANumber, OutOfRange };

std::string toText(ParseError e) {
    switch (e) {
        case ParseError::Empty: return "empty input";
        case ParseError::NotANumber: return "not a number";
        case ParseError::OutOfRange: return "out of range";
    }
    return "?";
}

std::expected<double, ParseError> parseVoltage(const std::string& s) {
    if (s.empty()) return std::unexpected(ParseError::Empty);
    try {
        std::size_t used = 0;
        double v = std::stod(s, &used);
        if (used != s.size()) return std::unexpected(ParseError::NotANumber);
        if (v < 0 || v > 1000) return std::unexpected(ParseError::OutOfRange);
        return v;
    } catch (const std::exception&) {
        return std::unexpected(ParseError::NotANumber);
    }
}

std::expected<double, ParseError> toKilovolts(double v) { return v / 1000.0; }

int main() {
    for (std::string s : {"230", "", "abc", "11000", "415.5"}) {
        auto r = parseVoltage(s).and_then(toKilovolts).transform([](double kv) { return kv * 1.05; });   // chain steps
        if (r) std::cout << '"' << s << "\" -> " << *r << " kV with 5% margin\n";
        else std::cout << '"' << s << "\" -> error: " << toText(r.error()) << '\n';
    }
}
