// Day 038 · string_view, Characters and String Streams
// Parsing and building text with string streams
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::istringstream in("R 231.4 12.5\nY 229.8 11.9\nB 232.1 13.2\n");
    std::string phase;
    double v, i, total = 0;
    while (in >> phase >> v >> i) {
        std::cout << phase << ": " << v * i << " VA\n";
        total += v * i;
    }
    std::ostringstream out;
    out << std::fixed << std::setprecision(1) << "total apparent power " << total / 1000 << " kVA";
    std::string report = out.str();
    std::cout << report << " (" << report.size() << " chars)\n";

    std::istringstream csv("2026-11-28,Sector 7,EM-104,412.5");
    std::vector<std::string> fields;
    for (std::string f; std::getline(csv, f, ',');) fields.push_back(f);
    std::cout << "fields: " << fields.size() << ", meter " << fields[2] << ", kWh " << std::stod(fields[3]) << '\n';

    std::string sentence = "  java   is   fast   and   c++   is   faster ";
    std::istringstream words(sentence);
    int n = 0;
    for (std::string w; words >> w;) ++n;
    std::cout << "word count: " << n << '\n';
}
