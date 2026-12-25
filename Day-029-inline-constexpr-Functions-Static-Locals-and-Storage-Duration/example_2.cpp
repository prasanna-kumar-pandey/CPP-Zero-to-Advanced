// Day 029 · inline, constexpr Functions, Static Locals and Storage Duration
// Lifetimes: automatic, static and thread_local
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <thread>

struct Tracer {
    const char* name;
    explicit Tracer(const char* n) : name(n) { std::cout << "  construct " << name << '\n'; }
    ~Tracer() { std::cout << "  destroy   " << name << '\n'; }
};

Tracer globalTracer("global (static storage)");
thread_local int perThread = 0;

void f() {
    static Tracer once("static local in f");
    Tracer local("automatic local in f");
}

int main() {
    std::cout << "main starts\n";
    f();
    f();                                         // the static local is NOT created again
    std::thread t([] { perThread = 42; std::cout << "  thread sees perThread = " << perThread << '\n'; });
    t.join();
    std::cout << "main thread still has perThread = " << perThread << '\n';
    std::cout << "main ends (statics are destroyed after this)\n";
}
