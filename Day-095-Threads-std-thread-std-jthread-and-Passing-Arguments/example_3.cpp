// Day 095 · Threads: std::thread, std::jthread and Passing Arguments
// std::jthread with stop_token: cooperative cancellation
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>

int main() {
    using namespace std::chrono_literals;
    std::atomic<int> samples{0};
    {
        std::jthread logger([&samples](std::stop_token st) {
            while (!st.stop_requested()) {                     // check regularly whether we should stop
                ++samples;
                std::this_thread::sleep_for(10ms);
            }
        });
        std::this_thread::sleep_for(120ms);
        logger.request_stop();                                 // ask it to finish
    }                                                          // jthread joins automatically here
    std::cout << "logger stopped cleanly after collecting " << (samples > 3 ? "several" : "few") << " samples\n";
    std::jthread quick([] { std::cout << "a jthread needs no join() call\n"; });
}
