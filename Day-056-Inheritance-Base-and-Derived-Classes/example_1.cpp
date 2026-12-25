// Day 056 · Inheritance: Base and Derived Classes
// A three-level hierarchy with base initialization
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <format>
#include <iostream>
#include <string>

class Employee {                                             // members are initialized in declaration order
public:
    Employee(std::string name, double basic) : basic_(basic), name_(std::move(name)) { std::cout << "  Employee(" << name_ << ")\n"; }
    double salary() const { return basic_ * 1.4; }          // basic + 40% DA
    const std::string& name() const { return name_; }
protected:
    double basic_;                                           // visible to derived classes
private:
    std::string name_;
};

class Engineer : public Employee {
public:
    Engineer(std::string name, double basic, double site) : Employee(std::move(name), basic), site_(site) { std::cout << "  Engineer\n"; }
    double salary() const { return Employee::salary() + site_; }   // reuse the base version
protected:
    double site_;
};

class ChiefEngineer : public Engineer {
public:
    ChiefEngineer(std::string name, double basic, double site, int team) : Engineer(std::move(name), basic, site), team_(team) { std::cout << "  ChiefEngineer\n"; }
    double salary() const { return Engineer::salary() + 1500.0 * team_ + 0.05 * basic_; }
private:
    int team_;
};

int main() {
    Employee e("Omkar", 30000);
    Engineer g("Pallavi", 45000, 8000);
    ChiefEngineer c("Raghav", 70000, 12000, 6);
    std::cout << std::format("{:<8} {:>10.2f}\n{:<8} {:>10.2f}\n{:<8} {:>10.2f}\n", e.name(), e.salary(), g.name(), g.salary(), c.name(), c.salary());
}
