// Day 051 · static Members, Friends and Singletons
// A thread-safe Meyers singleton for configuration
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <map>
#include <string>

class Config {
public:
    static Config& instance() {
        static Config cfg;                    // created once, on first use, thread-safe
        return cfg;
    }
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;
    const std::string& get(const std::string& key) const { return values_.at(key); }
    void set(const std::string& key, std::string v) { values_[key] = std::move(v); }
private:
    Config() { std::cout << "  (config loaded)\n"; values_ = {{"grid.voltage", "230"}, {"mode", "island"}}; }
    std::map<std::string, std::string> values_;
};

int main() {
    const std::string& v = Config::instance().get("grid.voltage");   // first use creates the object
    std::cout << "voltage " << v << '\n';
    Config::instance().set("mode", "grid-connected");
    std::cout << "mode " << Config::instance().get("mode") << ", same object: " << std::boolalpha << (&Config::instance() == &Config::instance()) << '\n';
}
