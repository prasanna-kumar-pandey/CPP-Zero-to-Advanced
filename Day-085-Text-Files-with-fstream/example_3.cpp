// Day 085 · Text Files with fstream
// A simple to-do file: load, modify and save back
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> load(const std::string& path) {
    std::vector<std::string> items;
    std::ifstream in(path);
    for (std::string line; std::getline(in, line);) if (!line.empty()) items.push_back(line);
    return items;
}

void save(const std::string& path, const std::vector<std::string>& items) {
    std::ofstream out(path);
    for (const auto& s : items) out << s << '\n';
}

int main() {
    save("todo.txt", {"[ ] wire the DB", "[ ] test the RCCB", "[ ] label the circuits"});
    auto items = load("todo.txt");
    items[1] = "[x] test the RCCB";
    items.push_back("[ ] earth pit check");
    save("todo.txt", items);
    for (const auto& s : load("todo.txt")) std::cout << s << '\n';
}
