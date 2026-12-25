// Day 071 · Sequence Containers: vector, deque, list, forward_list and array
// list: stable iterators, splice and list-specific operations
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <list>
#include <string>

void print(const std::string& label, const std::list<std::string>& l) {
    std::cout << label << ':';
    for (const auto& s : l) std::cout << ' ' << s;
    std::cout << '\n';
}

int main() {
    std::list<std::string> queue{"Gita", "Harsh", "Ira", "Jai"};
    auto ira = std::next(queue.begin(), 2);
    queue.push_front("VIP-Kunal");
    queue.insert(ira, "Hema");                 // insert before Ira: 'ira' iterator is still valid
    print("queue", queue);
    std::list<std::string> priority{"Ambulance", "Fire"};
    queue.splice(queue.begin(), priority);     // move nodes from one list to another: O(1), no copying
    print("after splice", queue);
    print("priority now", priority);
    queue.remove_if([](const std::string& s) { return s.starts_with("VIP"); });
    queue.sort();
    print("sorted, VIPs removed", queue);
    std::cout << "*ira still points to " << *ira << '\n';
}
