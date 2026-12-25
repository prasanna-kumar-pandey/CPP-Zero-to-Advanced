// Day 055 · Move Semantics: rvalue References, std::move and the Rules of Five and Zero
// The rule of zero: let members do the work
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Feeder {                                      // no destructor, no copy/move code: all generated correctly
public:
    Feeder(std::string name, std::vector<double> loads) : name_(std::move(name)), loads_(std::move(loads)) {}
    double total() const { double s = 0; for (double l : loads_) s += l; return s; }
    const std::string& name() const { return name_; }
private:
    std::string name_;
    std::vector<double> loads_;
};

class Substation {                                  // unique_ptr member: movable, not copyable - automatically
public:
    explicit Substation(std::string n) : name_(std::move(n)) {}
    void add(Feeder f) { feeders_.push_back(std::make_unique<Feeder>(std::move(f))); }
    double total() const { double s = 0; for (const auto& f : feeders_) s += f->total(); return s; }
private:
    std::string name_;
    std::vector<std::unique_ptr<Feeder>> feeders_;
};

int main() {
    Feeder f1("F1", {120, 80, 45});
    Feeder copy = f1;                               // generated copy
    Feeder moved = std::move(copy);                 // generated move
    std::cout << moved.name() << " total " << moved.total() << ", moved-from name is now \"" << copy.name() << "\" (valid but unspecified)\n";
    Substation s("Panipat-220");
    s.add(f1);
    s.add(Feeder("F2", {60, 60}));
    Substation s2 = std::move(s);                   // movable
    // Substation s3 = s2;                          error: copy deleted because of unique_ptr
    std::cout << "substation total " << s2.total() << " kW\n";
}
