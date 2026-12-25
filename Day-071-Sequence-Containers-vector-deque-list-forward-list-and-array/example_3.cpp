// Day 071 · Sequence Containers: vector, deque, list, forward_list and array
// Choosing a container: benchmark of front insertion and random access
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <chrono>
#include <deque>
#include <iostream>
#include <list>
#include <vector>

template <typename F>
long long timeUs(F f) {
    auto t0 = std::chrono::steady_clock::now();
    f();
    return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - t0).count();
}

int main() {
    const int n = 20'000;
    std::vector<int> v;
    std::deque<int> d;
    std::list<int> l;
    auto tv = timeUs([&] { for (int i = 0; i < n; ++i) v.insert(v.begin(), i); });
    auto td = timeUs([&] { for (int i = 0; i < n; ++i) d.push_front(i); });
    auto tl = timeUs([&] { for (int i = 0; i < n; ++i) l.push_front(i); });
    std::cout << "front insertion: deque and list beat vector: " << std::boolalpha << (td < tv && tl < tv) << '\n';
    long long s1 = 0, s2 = 0;
    auto rv = timeUs([&] { for (int i = 0; i < n; ++i) s1 += v[static_cast<std::size_t>(i * 7 % n)]; });
    auto rl = timeUs([&] { for (int i = 0; i < 2000; ++i) { auto it = l.begin(); std::advance(it, i * 7 % n); s2 += *it; } });
    std::cout << "random access: vector (" << n << " lookups) faster than list (only 2000 lookups): " << (rv < rl) << '\n';
    std::cout << "sizes " << v.size() << ' ' << d.size() << ' ' << l.size() << " (sums " << (s1 > 0) << (s2 > 0) << ")\n";
}
