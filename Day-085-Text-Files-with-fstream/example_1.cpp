// Day 085 · Text Files with fstream
// Writing, appending and reading a text log
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <fstream>
#include <iostream>
#include <string>

int main() {
    {
        std::ofstream out("events.log");                       // creates or truncates
        if (!out) { std::cerr << "cannot create file\n"; return 1; }
        out << "08:00 grid connected\n";
        out << "09:15 solar output 3.2 kW\n";
    }                                                           // closed here
    {
        std::ofstream app("events.log", std::ios::app);        // append mode
        app << "11:40 battery fully charged\n";
    }
    std::ifstream in("events.log");
    std::string line;
    int n = 0;
    while (std::getline(in, line)) std::cout << ++n << ": " << line << '\n';
    std::ifstream missing("does_not_exist.txt");
    std::cout << "opening a missing file fails: " << std::boolalpha << !missing << '\n';
}
