// Day 073 · Unordered Containers and Custom Hash Functions
// unordered_map: fast lookups, buckets and reserve
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    std::unordered_map<std::string, double> tariff{{"domestic", 4.5}, {"commercial", 7.8}, {"industrial", 6.9}, {"agriculture", 1.2}};
    tariff["street-light"] = 5.0;
    for (const auto& [k, v] : tariff) std::cout << k << '=' << v << ' ';
    std::cout << "(no particular order)\n";
    std::cout << "buckets " << tariff.bucket_count() << ", load factor " << tariff.load_factor() << ", 'domestic' is in bucket " << tariff.bucket("domestic") << '\n';
    std::unordered_map<int, int> big;
    big.reserve(100'000);                               // avoids repeated rehashing
    for (int i = 0; i < 100'000; ++i) big[i * 7] = i;
    std::cout << "big map size " << big.size() << ", lookup 700 -> " << big.at(700) << ", contains 701? " << std::boolalpha << big.contains(701) << '\n';
}
