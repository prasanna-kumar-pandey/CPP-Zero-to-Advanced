// Day 086 · Binary Files and Serialisation
// Updating a record in place and inspecting bytes in hex
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>

struct Account { std::int32_t id; std::int32_t balancePaise; };

int main() {
    {
        std::ofstream out("accounts.bin", std::ios::binary);
        for (std::int32_t i = 0; i < 3; ++i) { Account a{100 + i, (i + 1) * 50000}; out.write(reinterpret_cast<const char*>(&a), sizeof a); }
    }
    {
        std::fstream f("accounts.bin", std::ios::in | std::ios::out | std::ios::binary);
        Account a{};
        f.seekg(sizeof(Account));                                       // record 1
        f.read(reinterpret_cast<char*>(&a), sizeof a);
        a.balancePaise -= 12550;                                        // withdraw Rs 125.50
        f.seekp(sizeof(Account));
        f.write(reinterpret_cast<const char*>(&a), sizeof a);
    }
    std::ifstream in("accounts.bin", std::ios::binary);
    for (Account a{}; in.read(reinterpret_cast<char*>(&a), sizeof a);)
        std::cout << "account " << a.id << ": Rs " << a.balancePaise / 100 << '.' << std::setw(2) << std::setfill('0') << a.balancePaise % 100 << std::setfill(' ') << '\n';
    std::ifstream raw("accounts.bin", std::ios::binary);
    std::cout << "first 8 bytes:";
    for (int i = 0; i < 8; ++i) std::cout << ' ' << std::hex << std::setw(2) << std::setfill('0') << raw.get();
    std::cout << std::dec << "  (little-endian: 100 = 0x64 comes first)\n";
}
