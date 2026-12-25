// Day 069 · CRTP, Static Polymorphism and Policy-Based Design
// Policy-based design: a logger configured with template parameters
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <chrono>
#include <iostream>
#include <sstream>
#include <string>

struct ConsoleSink { void write(const std::string& s) { std::cout << s << '\n'; } };
struct MemorySink { std::ostringstream buffer; void write(const std::string& s) { buffer << s << ';'; } };

struct NoPrefix { static std::string prefix(int) { return ""; } };
struct LevelPrefix { static std::string prefix(int level) { return level >= 2 ? "[ERROR] " : level == 1 ? "[WARN]  " : "[INFO]  "; } };

template <typename Sink, typename Prefix = LevelPrefix, int MinLevel = 0>
class Logger {
public:
    void log(int level, const std::string& msg) {
        if (level < MinLevel) return;                             // filtered out at compile-time cost of nothing
        sink_.write(Prefix::prefix(level) + msg);
        ++written_;
    }
    Sink& sink() { return sink_; }
    int written() const { return written_; }
private:
    Sink sink_;
    int written_ = 0;
};

int main() {
    Logger<ConsoleSink> console;
    console.log(0, "controller started");
    console.log(2, "inverter fault E-42");
    Logger<MemorySink, NoPrefix, 1> quiet;                           // only warnings and errors, kept in memory
    quiet.log(0, "ignored");
    quiet.log(1, "battery at 18%");
    quiet.log(2, "grid lost");
    std::cout << "memory sink: " << quiet.sink().buffer.str() << " (" << quiet.written() << " written)\n";
}
