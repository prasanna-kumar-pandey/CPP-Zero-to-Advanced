// Day 034 · std::vector in Depth
// Creating, adding, accessing and removing
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>
#include <vector>

void print(const std::string& label, const std::vector<int>& v) {
    std::cout << label << ':';
    for (int x : v) std::cout << ' ' << x;
    std::cout << "  (size " << v.size() << ")\n";
}

int main() {
    std::vector<int> v{10, 20, 30};
    v.push_back(40);
    v.emplace_back(50);
    print("after push_back", v);
    v.insert(v.begin() + 1, 15);
    print("insert at 1", v);
    v.erase(v.begin() + 3);
    print("erase index 3", v);
    std::cout << "front " << v.front() << ", back " << v.back() << ", v[2] " << v[2] << '\n';
    v.pop_back();
    v.resize(7, -1);
    print("pop_back + resize(7, -1)", v);
    std::erase_if(v, [](int x) { return x < 0; });
    print("erase_if negatives", v);
    std::vector<std::vector<int>> nested(2, std::vector<int>(3, 0));
    nested[1][2] = 9;
    std::cout << "nested[1][2] = " << nested[1][2] << ", empty()? " << std::boolalpha << v.empty() << '\n';
}
