# Day 103 · Low-Level C++: Unions, Bit-Fields, volatile, Placement new and Alignment

_Advanced C++ and Tooling_

Used in embedded and systems code:
- **union** — members share the same memory; only the last written member may be read (reading another is UB in C++; use `std::bit_cast` or `memcpy` for type punning). Tagged unions → prefer `std::variant`.
- **Bit-fields** — `unsigned ready : 1;` pack flags into bits (layout is implementation-defined; fine inside one program, not for wire formats).
- **volatile** — the compiler must not optimise away reads/writes (memory-mapped hardware registers). It is **not** for thread synchronisation.
- **Placement new** — construct an object in memory you already have: `new (buffer) T(args)`; call the destructor yourself: `p->~T()` (or `std::destroy_at`).
- `alignas`, `alignof`, `std::aligned_storage` (deprecated) → `alignas(T) std::byte buf[sizeof(T)]`.
- `std::byte`, `std::memcpy`, `reinterpret_cast` rules (strict aliasing).

## Examples

### Example 1: A status register with bit-fields and a manual bit-mask version  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cstdint>
#include <iostream>

struct StatusBits {
    std::uint8_t gridOk : 1;
    std::uint8_t batteryCharging : 1;
    std::uint8_t inverterFault : 1;
    std::uint8_t mode : 2;            // 0..3
    std::uint8_t reserved : 3;
};

namespace reg {
constexpr std::uint8_t GRID_OK = 1u << 0, CHARGING = 1u << 1, FAULT = 1u << 2, MODE_SHIFT = 3, MODE_MASK = 0b11u << MODE_SHIFT;
}

int main() {
    StatusBits s{};
    s.gridOk = 1;
    s.mode = 2;
    std::cout << "sizeof(StatusBits) = " << sizeof(StatusBits) << " byte, mode " << static_cast<int>(s.mode) << ", fault " << static_cast<int>(s.inverterFault) << '\n';
    std::uint8_t r = 0;                                           // the portable way for real registers and protocols
    r |= reg::GRID_OK;
    r = static_cast<std::uint8_t>((r & ~reg::MODE_MASK) | (2u << reg::MODE_SHIFT));
    r |= reg::FAULT;
    std::cout << "register 0x" << std::hex << static_cast<int>(r) << std::dec << ": grid " << ((r & reg::GRID_OK) != 0) << ", fault " << ((r & reg::FAULT) != 0)
              << ", mode " << ((r & reg::MODE_MASK) >> reg::MODE_SHIFT) << '\n';
    r = static_cast<std::uint8_t>(r & ~reg::FAULT);               // clear the fault bit
    std::cout << "after clearing the fault: 0x" << std::hex << static_cast<int>(r) << std::dec << '\n';
}
```

### Example 2: Unions, a tagged union and safe type punning with memcpy and bit_cast  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <bit>
#include <cstdint>
#include <cstring>
#include <iostream>

union Value {                                       // all members share 8 bytes
    std::int64_t i;
    double d;
};

struct Tagged {
    enum class Kind { Int, Real } kind;
    Value v;
};

void print(const Tagged& t) {
    if (t.kind == Tagged::Kind::Int) std::cout << "int " << t.v.i << '\n';
    else std::cout << "real " << t.v.d << '\n';      // read only the member that was written
}

int main() {
    std::cout << "sizeof(Value) = " << sizeof(Value) << '\n';
    Tagged a{Tagged::Kind::Int, {.i = 42}};
    Tagged b{Tagged::Kind::Real, {.d = 230.5}};
    print(a);
    print(b);
    float f = 1.0f;
    std::uint32_t bits1;
    std::memcpy(&bits1, &f, sizeof f);               // classic safe punning
    auto bits2 = std::bit_cast<std::uint32_t>(f);    // C++20
    std::cout << std::hex << "1.0f as bits: 0x" << bits1 << " = 0x" << bits2 << std::dec << '\n';
}
```

### Example 3: volatile registers, placement new and a static memory buffer  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <new>
#include <string>

std::uint32_t fakeHardware[2] = {0, 0};                         // stands in for memory-mapped registers

struct Uart {
    volatile std::uint32_t* status;
    volatile std::uint32_t* data;
    void send(char c) {
        while (*status & 1u) {}                                  // volatile: re-read every time (busy flag)
        *data = static_cast<std::uint32_t>(c);
    }
};

struct Sensor {
    std::string name;
    double value;
    Sensor(std::string n, double v) : name(std::move(n)), value(v) { std::cout << "  construct " << name << '\n'; }
    ~Sensor() { std::cout << "  destroy " << name << '\n'; }
};

int main() {
    Uart u{&fakeHardware[0], &fakeHardware[1]};
    u.send('K');
    std::cout << "data register holds '" << static_cast<char>(fakeHardware[1]) << "'\n";

    alignas(Sensor) std::byte buffer[sizeof(Sensor)];            // memory with no object in it yet (no heap)
    Sensor* s = new (buffer) Sensor("temp-1", 21.5);             // placement new: construct in that memory
    std::cout << "  " << s->name << " = " << s->value << ", stored at the buffer address: " << std::boolalpha << (static_cast<void*>(s) == static_cast<void*>(buffer)) << '\n';
    std::destroy_at(s);                                          // we must call the destructor ourselves
    std::cout << "alignof(Sensor) = " << alignof(Sensor) << ", alignof(double) = " << alignof(double) << '\n';
}
```

## Practice

1. Model the flags of a circuit breaker (tripped, locked, remote, 3-bit trip class) with bit-fields and masks.
2. Print the bytes of a `double` with `std::bit_cast` to `std::array<std::byte, 8>`.
3. Write a fixed-size object pool that constructs objects with placement new.
4. Why is `volatile` not enough for sharing data between threads?

---

[⬅ Day 102](../Day-102-The-Preprocessor-Macros-Conditional-Compilation-and-Include-Guards/README.md) · [🏠 Home](../README.md) · [Day 104 ➡](../Day-104-Undefined-Behaviour-and-Sanitizers/README.md)
