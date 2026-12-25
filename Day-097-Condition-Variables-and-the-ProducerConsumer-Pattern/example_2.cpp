// Day 097 · Condition Variables and the Producer–Consumer Pattern
// Ping-pong: two threads taking turns with one condition variable
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

int main() {
    std::mutex m;
    std::condition_variable cv;
    bool pingTurn = true;
    std::string log;
    auto player = [&](bool isPing, const char* word) {
        for (int i = 0; i < 4; ++i) {
            std::unique_lock lock(m);
            cv.wait(lock, [&] { return pingTurn == isPing; });
            log += word;
            log += ' ';
            pingTurn = !pingTurn;
            cv.notify_one();
        }
    };
    std::thread a(player, true, "ping"), b(player, false, "pong");
    a.join();
    b.join();
    std::cout << log << '\n';
}
