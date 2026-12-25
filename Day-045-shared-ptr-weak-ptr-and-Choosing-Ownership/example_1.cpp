// Day 045 · shared_ptr, weak_ptr and Choosing Ownership
// shared_ptr reference counting
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct Tariff {
    std::string name;
    double rate;
    ~Tariff() { std::cout << "  tariff " << name << " deleted\n"; }
};

struct Consumer {
    std::string id;
    std::shared_ptr<Tariff> tariff;               // many consumers share one tariff object
};

int main() {
    auto domestic = std::make_shared<Tariff>("domestic", 4.5);   // C++20: aggregates can be built with ( )
    std::cout << "use_count after create: " << domestic.use_count() << '\n';
    std::vector<Consumer> consumers{{"C-1", domestic}, {"C-2", domestic}, {"C-3", domestic}};
    std::cout << "use_count with 3 consumers: " << domestic.use_count() << '\n';
    domestic->rate = 4.75;                        // all consumers see the change
    std::cout << "C-2 rate: " << consumers[1].tariff->rate << '\n';
    domestic.reset();
    std::cout << "after main's pointer reset: " << consumers[0].tariff.use_count() << '\n';
    consumers.clear();                            // last owner gone -> deleted
    std::cout << "end of main\n";
}
