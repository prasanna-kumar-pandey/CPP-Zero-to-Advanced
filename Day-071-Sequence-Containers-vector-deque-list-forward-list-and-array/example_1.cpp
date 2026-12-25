// Day 071 · Sequence Containers: vector, deque, list, forward_list and array
// deque: a double-ended sliding window
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <deque>
#include <iostream>

int main() {
    std::deque<int> window;
    const std::size_t size = 4;
    for (int v : {230, 232, 229, 241, 250, 238, 231}) {
        window.push_back(v);
        if (window.size() > size) window.pop_front();     // O(1) at the front too
        double avg = 0;
        for (int x : window) avg += x;
        std::cout << "new " << v << " -> window";
        for (int x : window) std::cout << ' ' << x;
        std::cout << ", average " << avg / static_cast<double>(window.size()) << '\n';
    }
    window.push_front(0);
    std::cout << "push_front works too: front " << window.front() << ", window[2] = " << window[2] << '\n';
}
