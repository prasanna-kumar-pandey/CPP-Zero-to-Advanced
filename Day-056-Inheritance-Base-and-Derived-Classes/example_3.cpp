// Day 056 · Inheritance: Base and Derived Classes
// Inheriting constructors and un-hiding base overloads
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <string>

class Logger {
public:
    explicit Logger(std::string prefix) : prefix_(std::move(prefix)) {}
    void log(const std::string& msg) const { std::cout << prefix_ << msg << '\n'; }
    void log(int code) const { std::cout << prefix_ << "code " << code << '\n'; }
protected:
    std::string prefix_;
};

class AlarmLogger : public Logger {
public:
    using Logger::Logger;                        // inherit Logger(std::string)
    using Logger::log;                           // without this, log(int) and log(string) would be hidden
    void log(double value) const { std::cout << prefix_ << "ALARM value " << value << '\n'; }
};

int main() {
    AlarmLogger a("[scada] ");
    a.log("breaker CB-3 opened");
    a.log(42);
    a.log(262.5);
}
