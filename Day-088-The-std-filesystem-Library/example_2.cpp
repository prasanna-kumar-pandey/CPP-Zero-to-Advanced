// Day 088 · The std::filesystem Library
// Creating folders and files, listing a directory tree and sizes
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <filesystem>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <set>
#include <string>

namespace fs = std::filesystem;

int main() {
    fs::path root = "site_data";
    fs::remove_all(root);                                          // start clean
    fs::create_directories(root / "2026" / "nov");
    fs::create_directories(root / "2026" / "dec");
    std::ofstream(root / "2026" / "nov" / "day01.csv") << "t,kw\n0,1.2\n1,1.4\n";
    std::ofstream(root / "2026" / "nov" / "day02.csv") << "t,kw\n0,0.9\n";
    std::ofstream(root / "2026" / "dec" / "notes.txt") << "inverter serviced";
    std::ofstream(root / "readme.md") << "# site data";
    std::set<std::string> lines;                                    // sorted so the output does not depend on the OS
    std::uintmax_t total = 0;
    for (const auto& e : fs::recursive_directory_iterator(root)) {
        std::string kind = e.is_directory() ? "dir " : "file";
        std::string size = e.is_regular_file() ? " " + std::to_string(e.file_size()) + " bytes" : "";
        if (e.is_regular_file()) total += e.file_size();
        lines.insert(kind + " " + fs::relative(e.path(), root).generic_string() + size);
    }
    for (const auto& l : lines) std::cout << l << '\n';
    std::cout << "total " << total << " bytes\n";
}
