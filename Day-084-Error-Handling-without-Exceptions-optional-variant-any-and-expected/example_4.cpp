// Day 084 · Error Handling without Exceptions: optional, variant, any and expected
// std::any and std::error_code
// Compile: g++ -std=c++20 -Wall -Wextra example_4.cpp -o example_4
// Run:     ./example_4      (Windows: example_4.exe)
#include <any>
#include <iostream>
#include <map>
#include <string>
#include <system_error>

std::error_code openPort(int port) {
    if (port < 1024) return std::make_error_code(std::errc::permission_denied);
    if (port > 65535) return std::make_error_code(std::errc::invalid_argument);
    return {};                                                  // success
}

int main() {
    std::map<std::string, std::any> settings{{"baud", 9600}, {"port", std::string("COM3")}, {"timeout", 1.5}, {"verbose", true}};
    for (const auto& [k, v] : settings) {
        std::cout << k << " = ";
        if (v.type() == typeid(int)) std::cout << std::any_cast<int>(v);
        else if (v.type() == typeid(double)) std::cout << std::any_cast<double>(v);
        else if (v.type() == typeid(std::string)) std::cout << std::any_cast<std::string>(v);
        else if (v.type() == typeid(bool)) std::cout << std::boolalpha << std::any_cast<bool>(v);
        std::cout << '\n';
    }
    for (int p : {80, 8080, 70000}) {
        auto ec = openPort(p);
        std::cout << "port " << p << ": " << (ec ? ec.message() : std::string("opened")) << '\n';
    }
}
