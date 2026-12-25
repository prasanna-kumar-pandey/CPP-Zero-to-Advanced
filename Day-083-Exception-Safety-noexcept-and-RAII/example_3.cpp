// Day 083 · Exception Safety, noexcept and RAII
// noexcept: why vector copies when the move constructor may throw
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct SafeMove {
    std::string data = "x";
    SafeMove() = default;
    SafeMove(const SafeMove& o) : data(o.data) { ++copies; }
    SafeMove(SafeMove&& o) noexcept : data(std::move(o.data)) { ++moves; }
    inline static int copies = 0, moves = 0;
};

struct RiskyMove {
    std::string data = "x";
    RiskyMove() = default;
    RiskyMove(const RiskyMove& o) : data(o.data) { ++copies; }
    RiskyMove(RiskyMove&& o) : data(std::move(o.data)) { ++moves; }      // not noexcept
    inline static int copies = 0, moves = 0;
};

int sum(int a, int b) noexcept { return a + b; }
int risky(int a) { return a; }

int main() {
    std::vector<SafeMove> a(4);
    std::vector<RiskyMove> b(4);
    a.reserve(100);                                    // reallocation
    b.reserve(100);
    std::cout << "noexcept move: " << SafeMove::moves << " moves, " << SafeMove::copies << " copies\n";
    std::cout << "throwing move: " << RiskyMove::moves << " moves, " << RiskyMove::copies << " copies\n";
    std::cout << std::boolalpha << "sum is noexcept: " << noexcept(sum(1, 2)) << ", risky is noexcept: " << noexcept(risky(1)) << '\n';
}
