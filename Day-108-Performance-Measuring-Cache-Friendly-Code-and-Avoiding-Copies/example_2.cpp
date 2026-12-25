// Day 108 · Performance: Measuring, Cache-Friendly Code and Avoiding Copies
// Counting copies: pass by value vs const reference, reserve, emplace and move
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Tracked {
    std::string data;
    explicit Tracked(std::string d) : data(std::move(d)) {}
    Tracked(const Tracked& o) : data(o.data) { ++copies; }
    Tracked(Tracked&& o) noexcept : data(std::move(o.data)) { ++moves; }
    Tracked& operator=(const Tracked&) = default;
    Tracked& operator=(Tracked&&) = default;
    inline static int copies = 0, moves = 0;
    static void report(const char* what) { std::cout << what << ": " << copies << " copies, " << moves << " moves\n"; copies = moves = 0; }
};

std::size_t byValue(Tracked t) { return t.data.size(); }
std::size_t byRef(const Tracked& t) { return t.data.size(); }
Tracked make() { return Tracked("report"); }             // returned without a copy (RVO)

int main() {
    Tracked t("a long string that would be expensive to copy");
    for (int i = 0; i < 1000; ++i) byValue(t);
    Tracked::report("1000 calls by value");
    for (int i = 0; i < 1000; ++i) byRef(t);
    Tracked::report("1000 calls by const&");
    std::vector<Tracked> v1;
    for (int i = 0; i < 1000; ++i) v1.push_back(Tracked("x"));
    Tracked::report("push_back without reserve");
    std::vector<Tracked> v2;
    v2.reserve(1000);
    for (int i = 0; i < 1000; ++i) v2.emplace_back("x");
    Tracked::report("emplace_back with reserve");
    Tracked r = make();
    Tracked::report("returning a local object");
    (void)r;
}
