# Day 086 · Binary Files and Serialisation

_Files and Streams_

- Open with `std::ios::binary` to stop any newline translation (matters on Windows).
- `write(reinterpret_cast<const char*>(&obj), sizeof obj)` and `read(...)` for **trivially copyable** structs; `gcount()` tells how many bytes were read.
- Random access: `seekg/seekp(pos)`, `tellg/tellp()` — jump to record n at `n * sizeof(Record)`.
- Pitfalls: padding, endianness, `sizeof(long)` differs between platforms, and **never** write pointers or `std::string` objects directly — serialise their contents (length + bytes).
- `static_assert(std::is_trivially_copyable_v<Record>)` guards the struct.

## Examples

### Example 1: Writing and reading fixed-size records  ([`example_1.cpp`](example_1.cpp))

```cpp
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
```

### Example 2: Serialising strings and vectors safely (length + bytes)  ([`example_2.cpp`](example_2.cpp))

```cpp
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
```

### Example 3: Updating a record in place and inspecting bytes in hex  ([`example_3.cpp`](example_3.cpp))

```cpp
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
```

## Practice

1. Store 1000 random readings in a binary file and read back only the 500th.
2. Write a `Student` struct with a name to a binary file using the length-prefixed approach.
3. Compare the size of a text file and a binary file holding the same 10 000 doubles.
4. What goes wrong if you `write` a struct containing a `std::string`?

---

[⬅ Day 085](../Day-085-Text-Files-with-fstream/README.md) · [🏠 Home](../README.md) · [Day 087 ➡](../Day-087-String-Streams-CSV-Processing-and-Stream-Manipulators/README.md)
