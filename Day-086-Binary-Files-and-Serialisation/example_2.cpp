// Day 086 · Binary Files and Serialisation
// Serialising strings and vectors safely (length + bytes)
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Customer { std::string name; std::vector<double> monthlyKwh; };

void writeString(std::ostream& os, const std::string& s) {
    auto n = static_cast<std::uint32_t>(s.size());
    os.write(reinterpret_cast<const char*>(&n), sizeof n);
    os.write(s.data(), n);
}
std::string readString(std::istream& is) {
    std::uint32_t n = 0;
    is.read(reinterpret_cast<char*>(&n), sizeof n);
    std::string s(n, '\0');
    is.read(s.data(), n);
    return s;
}

void save(const std::string& path, const std::vector<Customer>& cs) {
    std::ofstream os(path, std::ios::binary);
    auto count = static_cast<std::uint32_t>(cs.size());
    os.write(reinterpret_cast<const char*>(&count), sizeof count);
    for (const auto& c : cs) {
        writeString(os, c.name);
        auto m = static_cast<std::uint32_t>(c.monthlyKwh.size());
        os.write(reinterpret_cast<const char*>(&m), sizeof m);
        os.write(reinterpret_cast<const char*>(c.monthlyKwh.data()), static_cast<std::streamsize>(m * sizeof(double)));
    }
}

std::vector<Customer> load(const std::string& path) {
    std::ifstream is(path, std::ios::binary);
    std::uint32_t count = 0;
    is.read(reinterpret_cast<char*>(&count), sizeof count);
    std::vector<Customer> cs(count);
    for (auto& c : cs) {
        c.name = readString(is);
        std::uint32_t m = 0;
        is.read(reinterpret_cast<char*>(&m), sizeof m);
        c.monthlyKwh.resize(m);
        is.read(reinterpret_cast<char*>(c.monthlyKwh.data()), static_cast<std::streamsize>(m * sizeof(double)));
    }
    return cs;
}

int main() {
    save("customers.dat", {{"Tara Joshi", {120, 135.5, 98}}, {"Uday Rana", {310, 290}}, {"Vani S", {}}});
    for (const auto& c : load("customers.dat")) {
        double total = 0;
        for (double k : c.monthlyKwh) total += k;
        std::cout << c.name << ": " << c.monthlyKwh.size() << " months, " << total << " kWh\n";
    }
}
