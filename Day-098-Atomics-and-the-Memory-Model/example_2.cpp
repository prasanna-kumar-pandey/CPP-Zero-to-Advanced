// Day 098 · Atomics and the Memory Model
// Release/acquire: publishing data from one thread to another
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <atomic>
#include <iostream>
#include <string>
#include <thread>

std::string config;                                      // ordinary data
std::atomic<bool> ready{false};

int main() {
    std::thread loader([] {
        config = "baud=9600;parity=N";                   // 1. write the data
        ready.store(true, std::memory_order_release);    // 2. publish: everything before is visible to an acquirer
    });
    std::thread user([] {
        while (!ready.load(std::memory_order_acquire)) {}  // 3. wait until published
        std::cout << "config seen by the second thread: " << config << '\n';   // 4. guaranteed to see the write
    });
    loader.join();
    user.join();
}
