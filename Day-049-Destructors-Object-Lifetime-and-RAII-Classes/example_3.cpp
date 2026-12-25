// Day 049 · Destructors, Object Lifetime and RAII Classes
// Counting live objects with a static counter
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <vector>

class Session {
public:
    Session() { ++alive_; ++created_; }
    Session(const Session&) { ++alive_; ++created_; }
    ~Session() { --alive_; }
    static int alive() { return alive_; }
    static int created() { return created_; }
private:
    inline static int alive_ = 0;          // C++17 inline static member
    inline static int created_ = 0;
};

int main() {
    {
        Session a, b;
        std::vector<Session> pool(3);
        std::cout << "alive " << Session::alive() << '\n';
    }
    std::cout << "after scope: alive " << Session::alive() << ", created in total " << Session::created() << '\n';
}
