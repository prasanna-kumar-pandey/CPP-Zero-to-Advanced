// Day 088 · The std::filesystem Library
// Copy, rename, remove and error handling with error_code
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <filesystem>
#include <fstream>
#include <iostream>
#include <system_error>

namespace fs = std::filesystem;

int main() {
    fs::path dir = "fs_demo";
    fs::remove_all(dir);
    fs::create_directory(dir);
    std::ofstream(dir / "config.ini") << "baud=9600\n";
    fs::copy_file(dir / "config.ini", dir / "config.bak");
    fs::rename(dir / "config.bak", dir / "config_2026.bak");
    std::cout << std::boolalpha << "backup exists: " << fs::exists(dir / "config_2026.bak") << ", old name exists: " << fs::exists(dir / "config.bak") << '\n';
    try {
        fs::copy_file(dir / "config.ini", dir / "config_2026.bak");    // already exists -> throws
    } catch (const fs::filesystem_error& e) {
        std::cout << "filesystem_error caught (file exists)\n";
    }
    std::error_code ec;
    auto size = fs::file_size(dir / "missing.txt", ec);                 // no exception, check ec
    std::cout << "file_size of a missing file: " << (ec ? "error: " + ec.message() : std::to_string(size)) << '\n';
    std::cout << "removed " << fs::remove_all(dir) << " entries\n";
}
