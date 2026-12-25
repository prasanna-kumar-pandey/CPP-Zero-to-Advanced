// Day 099 · Futures, std::async, std::promise and packaged_task
// Exceptions travel through futures; promise and set_exception
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <future>
#include <iostream>
#include <stdexcept>
#include <thread>

double readSensor(int id) {
    if (id == 2) throw std::runtime_error("sensor 2 not responding");
    return 20.0 + id;
}

int main() {
    for (int id = 1; id <= 3; ++id) {
        auto f = std::async(std::launch::async, readSensor, id);
        try { double c = f.get(); std::cout << "sensor " << id << ": " << c << " C\n"; }
        catch (const std::exception& e) { std::cout << "sensor " << id << " failed: " << e.what() << '\n'; }   // rethrown by get()
    }
    std::promise<std::string> p;
    std::future<std::string> result = p.get_future();
    std::thread worker([&p] {
        try { throw std::invalid_argument("bad checksum"); }
        catch (...) { p.set_exception(std::current_exception()); }
    });
    try { std::cout << result.get(); } catch (const std::exception& e) { std::cout << "promise delivered an exception: " << e.what() << '\n'; }
    worker.join();
}
