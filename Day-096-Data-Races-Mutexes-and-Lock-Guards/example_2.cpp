// Day 096 · Data Races, Mutexes and Lock Guards
// A thread-safe bank account and scoped_lock for transfers
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

class Account {
public:
    explicit Account(std::string name, long long paise) : name_(std::move(name)), balance_(paise) {}
    void deposit(long long p) { std::lock_guard lock(m_); balance_ += p; }
    long long balance() const { std::lock_guard lock(m_); return balance_; }
    friend bool transfer(Account& from, Account& to, long long p) {
        std::scoped_lock lock(from.m_, to.m_);             // locks both, in a deadlock-free way
        if (from.balance_ < p) return false;
        from.balance_ -= p;
        to.balance_ += p;
        return true;
    }
    const std::string& name() const { return name_; }
private:
    std::string name_;
    long long balance_;
    mutable std::mutex m_;                                 // mutable: lockable in const functions
};

int main() {
    Account a("Ishaan", 100'000), b("Jiya", 100'000);
    std::vector<std::thread> pool;
    for (int i = 0; i < 4; ++i) {
        pool.emplace_back([&] { for (int k = 0; k < 1000; ++k) transfer(a, b, 50); });   // a -> b
        pool.emplace_back([&] { for (int k = 0; k < 1000; ++k) transfer(b, a, 30); });   // b -> a, opposite order
    }
    for (auto& t : pool) t.join();
    std::cout << a.name() << ' ' << a.balance() << ", " << b.name() << ' ' << b.balance() << " (depends on thread timing)\ntotal " << a.balance() + b.balance() << " - money is always conserved\n";
}
