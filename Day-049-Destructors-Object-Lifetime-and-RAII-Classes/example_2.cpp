// Day 049 · Destructors, Object Lifetime and RAII Classes
// An RAII class owning a C resource (a FILE handle)
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>

class LogFile {
public:
    explicit LogFile(const std::string& path) : f_(std::fopen(path.c_str(), "w")), path_(path) {
        if (!f_) throw std::runtime_error("cannot open " + path);
    }
    ~LogFile() {
        if (f_) std::fclose(f_);
        std::cout << "  closed " << path_ << '\n';
    }
    LogFile(const LogFile&) = delete;               // one owner only (see the copy lesson)
    LogFile& operator=(const LogFile&) = delete;
    void write(const std::string& line) { std::fprintf(f_, "%s\n", line.c_str()); }
private:
    std::FILE* f_;
    std::string path_;
};

void process(LogFile& log, int step) {
    log.write("step " + std::to_string(step));
    if (step == 3) throw std::runtime_error("relay communication lost");
}

int main() {
    try {
        LogFile log("controller.log");
        for (int s = 1; s <= 5; ++s) process(log, s);
    } catch (const std::exception& e) {
        std::cout << "  error: " << e.what() << " (the file was still closed)\n";
    }
    std::remove("controller.log");
}
