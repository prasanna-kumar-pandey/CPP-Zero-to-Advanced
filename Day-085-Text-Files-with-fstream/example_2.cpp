// Day 085 · Text Files with fstream
// Reading numbers and words, counting lines, words and characters
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ofstream("report.txt") << "Solar plant report\nDay one produced good energy\n\nThe inverter was fine\n";
    std::ifstream in("report.txt");
    std::size_t lines = 0, words = 0, chars = 0;
    for (std::string line; std::getline(in, line);) {
        ++lines;
        chars += line.size();
        std::istringstream ls(line);
        for (std::string w; ls >> w;) ++words;
    }
    std::cout << lines << " lines, " << words << " words, " << chars << " characters\n";

    std::ofstream("readings.txt") << "230.5 231.2 229.8\n232.0 bad 228.9\n";
    std::ifstream r("readings.txt");
    double v, sum = 0;
    int count = 0;
    while (true) {
        if (r >> v) { sum += v; ++count; }
        else if (r.eof()) break;
        else { r.clear(); std::string junk; r >> junk; std::cout << "skipped '" << junk << "'\n"; }   // recover from fail state
    }
    std::cout << count << " readings, average " << sum / count << '\n';
}
