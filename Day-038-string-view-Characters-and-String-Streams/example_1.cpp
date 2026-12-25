// Day 038 · string_view, Characters and String Streams
// string_view: fast, read-only views
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

std::vector<std::string_view> split(std::string_view text, char sep) {
    std::vector<std::string_view> parts;
    while (true) {
        auto pos = text.find(sep);
        parts.push_back(text.substr(0, pos));
        if (pos == std::string_view::npos) break;
        text.remove_prefix(pos + 1);
    }
    return parts;
}

bool isMeterId(std::string_view s) { return s.starts_with("EM-") && s.size() == 6; }

int main() {
    std::string record = "EM-104,Sector 7,231.4,12.8,OK";
    for (auto p : split(record, ',')) std::cout << '[' << p << "] ";
    std::cout << '\n' << std::boolalpha << isMeterId("EM-104") << ' ' << isMeterId(record) << '\n';
    std::string_view v = "literal views need no allocation";
    std::cout << v.substr(0, 7) << " | size " << v.size() << '\n';
    // std::string_view bad = std::string("temp");   dangling: the temporary string dies at the end of the statement
}
