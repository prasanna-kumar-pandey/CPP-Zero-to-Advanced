// Day 106 · Debugging: gdb, assert, Logging and std::source_location
// Logging with std::source_location (no macros needed)
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <source_location>
#include <string_view>

enum class Level { Debug, Info, Error };

void log(Level lvl, std::string_view msg, std::source_location where = std::source_location::current()) {
    static constexpr const char* names[] = {"DEBUG", "INFO ", "ERROR"};
    std::string_view file = where.file_name();
    if (auto slash = file.find_last_of("/\\"); slash != std::string_view::npos) file.remove_prefix(slash + 1);
    std::cout << '[' << names[static_cast<int>(lvl)] << "] " << file << ':' << where.line() << " in " << where.function_name() << ": " << msg << '\n';
}

double computeLoss(double amps) {
    log(Level::Debug, "computing loss");
    if (amps < 0) { log(Level::Error, "negative current"); return 0; }
    return amps * amps * 0.4;
}

int main() {
    log(Level::Info, "start");
    computeLoss(10);
    computeLoss(-1);
}
