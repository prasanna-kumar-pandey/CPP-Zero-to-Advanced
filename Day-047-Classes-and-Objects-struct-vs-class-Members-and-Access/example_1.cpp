// Day 047 · Classes and Objects: struct vs class, Members and Access
// A first class with private data and public methods
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <format>
#include <iostream>
#include <string>

class Transformer {
public:
    void setup(std::string id, double ratingKva) { id_ = std::move(id); ratingKva_ = ratingKva; }
    void addLoad(double kva) { if (kva > 0) loadKva_ += kva; }
    double loadPercent() const { return 100 * loadKva_ / ratingKva_; }
    bool overloaded() const { return loadKva_ > ratingKva_; }
    std::string describe() const;

private:
    std::string id_ = "unnamed";
    double ratingKva_ = 100;
    double loadKva_ = 0;
};

std::string Transformer::describe() const {                  // defined outside the class
    return std::format("{}: {:.0f}/{:.0f} kVA ({:.1f}%){}", id_, loadKva_, ratingKva_, loadPercent(), overloaded() ? " OVERLOADED" : "");
}

int main() {
    Transformer t1, t2;
    t1.setup("TR-01", 250);
    t1.addLoad(180);
    t2.setup("TR-02", 100);
    t2.addLoad(60);
    t2.addLoad(55);
    t2.addLoad(-500);                                          // rejected by the class
    std::cout << t1.describe() << '\n' << t2.describe() << '\n';
    // t1.loadKva_ = 1e9;   error: 'double Transformer::loadKva_' is private
}
