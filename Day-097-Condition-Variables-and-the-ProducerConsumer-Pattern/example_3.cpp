// Day 097 · Condition Variables and the Producer–Consumer Pattern
// wait_for with a timeout: a watchdog
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

int main() {
    using namespace std::chrono_literals;
    std::mutex m;
    std::condition_variable cv;
    bool heartbeat = false;
    std::thread device([&] {
        for (int i = 0; i < 3; ++i) {
            std::this_thread::sleep_for(20ms);
            { std::lock_guard lock(m); heartbeat = true; }
            cv.notify_one();
        }                                                   // then the device "hangs"
    });
    int beats = 0;
    while (true) {
        std::unique_lock lock(m);
        if (cv.wait_for(lock, 200ms, [&] { return heartbeat; })) { heartbeat = false; ++beats; }
        else { std::cout << "watchdog: no heartbeat for 200 ms after " << beats << " beats -> reset the device\n"; break; }
    }
    device.join();
}
