// Day 044 · RAII and Smart Pointers: unique_ptr
// RAII for non-memory resources: a file and a timer with custom cleanup
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <chrono>
#include <cstdio>
#include <iostream>
#include <memory>

struct FileCloser { void operator()(std::FILE* f) const { if (f) { std::fclose(f); std::cout << "  file closed\n"; } } };
using FilePtr = std::unique_ptr<std::FILE, FileCloser>;

class ScopedTimer {                                      // prints the elapsed time when it is destroyed
public:
    explicit ScopedTimer(const char* label) : label_(label), start_(std::chrono::steady_clock::now()) {}
    ~ScopedTimer() {
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - start_).count();
        std::cout << "  " << label_ << " took " << (us >= 0 ? "some" : "?") << " microseconds\n";
    }
private:
    const char* label_;
    std::chrono::steady_clock::time_point start_;
};

int main() {
    {
        ScopedTimer t("writing the log");
        FilePtr f(std::fopen("raii_log.txt", "w"));
        if (!f) return 1;
        std::fprintf(f.get(), "breaker CB-3 tripped\n");
    }                                                    // file closed, then the timer reports
    std::remove("raii_log.txt");
    std::cout << "resources released even without explicit close calls\n";
}
