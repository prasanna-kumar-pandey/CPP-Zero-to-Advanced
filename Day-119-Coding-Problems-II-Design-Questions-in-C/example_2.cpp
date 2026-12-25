// Day 119 · Coding Problems II: Design Questions in C++
// Meyers' singleton, a min-stack and a token-bucket rate limiter
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <iostream>
#include <stack>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

class Config {
public:
    static Config& instance() { static Config c; return c; }      // initialised once, thread-safe (C++11)
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;
    std::string site = "Kurukshetra substation";
private:
    Config() { ++created; }
public:
    inline static int created = 0;
};

class MinStack {
public:
    void push(int x) { data_.push(x); mins_.push(mins_.empty() ? x : std::min(x, mins_.top())); }
    void pop() { if (data_.empty()) throw std::out_of_range("empty"); data_.pop(); mins_.pop(); }
    int top() const { return data_.top(); }
    int min() const { return mins_.top(); }                       // O(1)
private:
    std::stack<int> data_, mins_;
};

class TokenBucket {
public:
    TokenBucket(double ratePerSec, double capacity) : rate_(ratePerSec), cap_(capacity), tokens_(capacity) {}
    bool allow(double nowSec) {
        tokens_ = std::min(cap_, tokens_ + (nowSec - last_) * rate_);
        last_ = nowSec;
        if (tokens_ < 1) return false;
        tokens_ -= 1;
        return true;
    }
private:
    double rate_, cap_, tokens_, last_ = 0;
};

int main() {
    std::vector<std::thread> ts;
    for (int i = 0; i < 4; ++i) ts.emplace_back([] { Config::instance(); });
    for (auto& t : ts) t.join();
    std::cout << Config::instance().site << ", created " << Config::created << " time\n";
    MinStack s;
    for (int x : {5, 3, 7, 2, 8}) s.push(x);
    std::cout << "min " << s.min();
    s.pop(); s.pop();
    std::cout << ", after two pops top " << s.top() << " min " << s.min() << '\n';
    TokenBucket api(2, 3);                                          // 2 requests per second, bursts of 3
    std::cout << "requests:";
    for (double t : {0.0, 0.1, 0.2, 0.3, 0.4, 1.0, 1.1, 1.2, 3.0}) std::cout << ' ' << t << (api.allow(t) ? "s:ok" : "s:DENY");
    std::cout << '\n';
}
