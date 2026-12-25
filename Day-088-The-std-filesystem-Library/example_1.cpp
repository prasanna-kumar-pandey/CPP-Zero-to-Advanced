// Day 088 · The std::filesystem Library
// Paths: joining and taking apart
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

int main() {
    fs::path project = "projects";
    fs::path file = project / "microgrid" / "data" / "load_2026.csv";
    std::cout << "full path:   " << file.string() << '\n'
              << "filename:    " << file.filename().string() << '\n'
              << "stem:        " << file.stem().string() << '\n'
              << "extension:   " << file.extension().string() << '\n'
              << "parent:      " << file.parent_path().string() << '\n';
    fs::path report = file;
    report.replace_extension(".txt");
    std::cout << "as txt:      " << report.string() << '\n';
    std::cout << "parts:";
    for (const auto& part : file) std::cout << " [" << part.string() << ']';
    std::cout << "\nis absolute? " << std::boolalpha << file.is_absolute() << '\n';
}
