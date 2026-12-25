// Day 054 · Copy Semantics: Copy Constructor, Copy Assignment and the Rule of Three
// Non-copyable resources and = delete
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class SerialPort {
public:
    explicit SerialPort(std::string dev) : dev_(std::move(dev)) { std::cout << "  open " << dev_ << '\n'; }
    ~SerialPort() { std::cout << "  close " << dev_ << '\n'; }
    SerialPort(const SerialPort&) = delete;                  // two objects must never own one port
    SerialPort& operator=(const SerialPort&) = delete;
    void send(const std::string& msg) { std::cout << "  " << dev_ << " <- " << msg << '\n'; }
private:
    std::string dev_;
};

void configure(SerialPort& port) { port.send("BAUD 9600"); }    // pass by reference instead of copying

int main() {
    SerialPort p("/dev/ttyUSB0");
    configure(p);
    // SerialPort q = p;   error: use of deleted copy constructor
    std::vector<std::unique_ptr<SerialPort>> ports;           // non-copyable objects in a container: hold them by unique_ptr
    ports.push_back(std::make_unique<SerialPort>("/dev/ttyS1"));
    ports.back()->send("PING");
}
