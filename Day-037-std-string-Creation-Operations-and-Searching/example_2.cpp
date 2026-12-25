// Day 037 · std::string: Creation, Operations and Searching
// Searching and replacing
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <string>

int main() {
    std::string text = "the transformer steps the voltage up and the current down";
    std::cout << "find \"the\": " << text.find("the") << ", rfind: " << text.rfind("the") << '\n';
    if (text.find("power") == std::string::npos) std::cout << "\"power\" not found (npos)\n";
    int count = 0;
    for (auto pos = text.find("the"); pos != std::string::npos; pos = text.find("the", pos + 1)) ++count;
    std::cout << "\"the\" occurs " << count << " times\n";

    std::string t = text;
    for (auto pos = t.find("the"); pos != std::string::npos; pos = t.find("the", pos + 1)) t.replace(pos, 3, "THE");
    std::cout << t << '\n';
    std::string path = "/home/student/notes/java/streams.md";
    std::cout << "file: " << path.substr(path.find_last_of('/') + 1) << ", extension: " << path.substr(path.find_last_of('.') + 1) << '\n';
    std::string padded = "   230 V   ";
    auto b = padded.find_first_not_of(' '), e = padded.find_last_not_of(' ');
    std::cout << "trimmed: [" << padded.substr(b, e - b + 1) << "]\n";
}
