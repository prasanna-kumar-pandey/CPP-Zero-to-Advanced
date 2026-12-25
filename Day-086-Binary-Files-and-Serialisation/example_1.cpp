// Day 086 · Binary Files and Serialisation
// Writing and reading fixed-size records
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cstdint>
#include <fstream>
#include <iostream>
#include <type_traits>
#include <vector>

struct Sample {
    std::uint32_t timestamp;
    float volts;
    float amps;
};
static_assert(std::is_trivially_copyable_v<Sample>);

int main() {
    std::vector<Sample> samples{{1000, 230.5f, 12.1f}, {1060, 229.8f, 13.4f}, {1120, 231.2f, 9.7f}, {1180, 228.4f, 15.0f}};
    {
        std::ofstream out("samples.bin", std::ios::binary);
        out.write(reinterpret_cast<const char*>(samples.data()), static_cast<std::streamsize>(samples.size() * sizeof(Sample)));
    }
    std::ifstream in("samples.bin", std::ios::binary | std::ios::ate);
    auto bytes = in.tellg();
    std::cout << "file size " << bytes << " bytes = " << bytes / static_cast<long>(sizeof(Sample)) << " records of " << sizeof(Sample) << " bytes\n";
    in.seekg(2 * static_cast<long>(sizeof(Sample)));                  // jump straight to record 2
    Sample s{};
    in.read(reinterpret_cast<char*>(&s), sizeof s);
    std::cout << "record 2: t=" << s.timestamp << " V=" << s.volts << " A=" << s.amps << " P=" << s.volts * s.amps << " W\n";
}
