// Day 099 · Futures, std::async, std::promise and packaged_task
// std::async: parallel tasks that return values
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cmath>
#include <future>
#include <iostream>
#include <vector>

bool isPrime(long long n) {
    if (n < 2) return false;
    for (long long d = 2; d * d <= n; ++d) if (n % d == 0) return false;
    return true;
}

long long countPrimes(long long from, long long to) {
    long long c = 0;
    for (long long n = from; n < to; ++n) c += isPrime(n);
    return c;
}

int main() {
    const long long limit = 200'000, parts = 4;
    std::vector<std::future<long long>> futures;
    for (long long p = 0; p < parts; ++p)
        futures.push_back(std::async(std::launch::async, countPrimes, p * limit / parts, (p + 1) * limit / parts));
    long long total = 0;
    for (auto& f : futures) total += f.get();                    // waits for each result
    std::cout << "primes below " << limit << ": " << total << " (single-threaded check " << countPrimes(0, limit) << ")\n";
}
