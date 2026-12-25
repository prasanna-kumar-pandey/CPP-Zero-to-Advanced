// Day 037 · std::string: Creation, Operations and Searching
// Building, comparing and accessing strings
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>

int main() {
    std::string first = "Prasanna", last = "Pandey";
    std::string full = first + " Kumar " + last;
    full += '!';
    std::cout << full << " (" << full.size() << " chars), first char " << full.front() << ", last " << full.back() << '\n';
    full.pop_back();
    std::string line(20, '=');
    std::cout << line << '\n' << full.substr(0, 8) << " | " << full.substr(full.size() - 6) << '\n';
    std::cout << std::boolalpha << "\"apple\" < \"banana\": " << (std::string("apple") < "banana") << ", compare: " << std::string("abc").compare("abd") << '\n';
    std::string s = "kurukshetra";
    for (char& c : s) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    std::cout << s << ", starts_with \"KURU\": " << s.starts_with("KURU") << ", ends_with \"RA\": " << s.ends_with("RA") << '\n';
    std::cout << "c_str for C functions: " << std::string("ok").c_str() << '\n';
}
