// Day 099 · Futures, std::async, std::promise and packaged_task
// packaged_task, deferred launch and shared_future
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <chrono>
#include <future>
#include <iostream>
#include <thread>
#include <vector>

int main() {
    std::packaged_task<double(double, double)> task([](double v, double i) { return v * i; });
    std::future<double> power = task.get_future();
    std::thread t(std::move(task), 230.0, 12.0);            // the task runs in another thread
    std::cout << "power = " << power.get() << " W\n";
    t.join();
    auto lazy = std::async(std::launch::deferred, [] { return 42; });
    std::cout << "deferred status: " << (lazy.wait_for(std::chrono::seconds(0)) == std::future_status::deferred ? "deferred (runs on get)" : "running") << ", value " << lazy.get() << '\n';
    std::promise<void> startSignal;
    std::shared_future<void> start = startSignal.get_future().share();
    std::vector<int> order(3);
    std::vector<std::thread> runners;
    for (int r = 0; r < 3; ++r) runners.emplace_back([start, r, &order] { start.wait(); order[static_cast<std::size_t>(r)] = r + 1; });
    startSignal.set_value();                                 // release all waiting threads at once
    for (auto& th : runners) th.join();
    std::cout << "all runners started: " << order[0] + order[1] + order[2] << " == 6\n";
}
