// Day 059 · Multiple Inheritance, the Diamond and Virtual Inheritance
// Multiple interfaces: the common, safe use
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>

struct Printable { virtual ~Printable() = default; virtual std::string print() const = 0; };
struct Serializable { virtual ~Serializable() = default; virtual std::string toCsv() const = 0; };
struct Validatable { virtual ~Validatable() = default; virtual bool valid() const = 0; };

class Reading : public Printable, public Serializable, public Validatable {
public:
    Reading(std::string meter, double v) : meter_(std::move(meter)), volts_(v) {}
    std::string print() const override { return meter_ + ": " + std::to_string(volts_) + " V"; }
    std::string toCsv() const override { return meter_ + "," + std::to_string(volts_); }
    bool valid() const override { return volts_ > 100 && volts_ < 300; }
private:
    std::string meter_;
    double volts_;
};

void show(const Printable& p) { std::cout << p.print() << '\n'; }
void save(const Serializable& s) { std::cout << "csv: " << s.toCsv() << '\n'; }

int main() {
    Reading r("EM-9", 231.5), bad("EM-10", 512);
    show(r); save(r);
    for (const Validatable* v : {static_cast<const Validatable*>(&r), static_cast<const Validatable*>(&bad)}) std::cout << "valid: " << v->valid() << '\n';
}
