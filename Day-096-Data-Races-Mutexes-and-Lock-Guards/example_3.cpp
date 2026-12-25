// Day 096 · Data Races, Mutexes and Lock Guards
// unique_lock, try_lock and shared_mutex for a read-mostly cache
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <iostream>
#include <map>
#include <mutex>
#include <shared_mutex>
#include <string>
#include <thread>
#include <vector>

class TariffTable {
public:
    double get(const std::string& k) const {
        std::shared_lock lock(m_);                       // many readers at the same time
        auto it = t_.find(k);
        return it == t_.end() ? 0 : it->second;
    }
    void set(const std::string& k, double v) {
        std::unique_lock lock(m_);                       // a writer is alone
        t_[k] = v;
    }
private:
    mutable std::shared_mutex m_;
    std::map<std::string, double> t_{{"domestic", 4.5}, {"commercial", 7.8}};
};

int main() {
    TariffTable table;
    std::vector<std::thread> readers;
    std::vector<double> sums(4);
    for (std::size_t r = 0; r < 4; ++r) readers.emplace_back([&, r] { for (int i = 0; i < 10'000; ++i) sums[r] += table.get("domestic"); });
    std::thread writer([&] { table.set("industrial", 6.9); });
    for (auto& t : readers) t.join();
    writer.join();
    std::cout << "reader 0 summed " << sums[0] << ", industrial = " << table.get("industrial") << '\n';
    std::mutex m;
    std::unique_lock lock(m, std::defer_lock);           // not locked yet
    std::cout << std::boolalpha << "try_lock: " << lock.try_lock() << ", owns: " << lock.owns_lock() << '\n';
    lock.unlock();
    std::cout << "after unlock owns: " << lock.owns_lock() << '\n';
}
