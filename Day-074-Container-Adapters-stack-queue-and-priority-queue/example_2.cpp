// Day 074 · Container Adapters: stack, queue and priority_queue
// queue: a print queue simulation
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <queue>
#include <string>

struct Job { std::string owner; int pages; };

int main() {
    std::queue<Job> printer;
    printer.push({"Asha", 12});
    printer.push({"Bilal", 3});
    printer.push({"Chirag", 25});
    printer.push({"Disha", 1});
    int clock = 0;
    while (!printer.empty()) {
        Job j = printer.front();
        printer.pop();
        clock += j.pages * 4;                              // 4 seconds per page
        std::cout << "t=" << clock << " s: printed " << j.pages << " pages for " << j.owner << ", " << printer.size() << " waiting\n";
    }
}
