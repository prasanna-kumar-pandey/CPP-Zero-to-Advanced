// Day 082 · The Exception Hierarchy and Custom Exceptions
// A custom exception hierarchy for a device driver
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <stdexcept>
#include <string>

class DeviceError : public std::runtime_error {
public:
    DeviceError(const std::string& device, const std::string& msg) : std::runtime_error(device + ": " + msg), device_(device) {}
    const std::string& device() const { return device_; }
private:
    std::string device_;
};

class TimeoutError : public DeviceError {
public:
    TimeoutError(const std::string& device, int ms) : DeviceError(device, "no reply in " + std::to_string(ms) + " ms"), ms_(ms) {}
    int milliseconds() const { return ms_; }
private:
    int ms_;
};

class ProtocolError : public DeviceError {
public:
    ProtocolError(const std::string& device, int code) : DeviceError(device, "protocol error code " + std::to_string(code)), code_(code) {}
    int code() const { return code_; }
private:
    int code_;
};

void query(const std::string& dev) {
    if (dev == "inverter") throw TimeoutError(dev, 500);
    if (dev == "bms") throw ProtocolError(dev, 0x83);
    if (dev == "relay") throw DeviceError(dev, "not powered");
}

int main() {
    for (std::string dev : {"meter", "inverter", "bms", "relay"}) {
        try {
            query(dev);
            std::cout << dev << ": ok\n";
        } catch (const TimeoutError& e) {
            std::cout << "retry later (" << e.milliseconds() << " ms): " << e.what() << '\n';
        } catch (const ProtocolError& e) {
            std::cout << "firmware issue, code 0x" << std::hex << e.code() << std::dec << ": " << e.what() << '\n';
        } catch (const DeviceError& e) {
            std::cout << "generic device problem on " << e.device() << ": " << e.what() << '\n';
        }
    }
}
