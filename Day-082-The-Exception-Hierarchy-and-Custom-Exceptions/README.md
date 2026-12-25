# Day 082 · The Exception Hierarchy and Custom Exceptions

_Error Handling_

## Standard exceptions (`<stdexcept>`, `<new>`, `<typeinfo>`...)
```
std::exception
├── std::logic_error       (bugs: invalid_argument, domain_error, length_error, out_of_range)
├── std::runtime_error     (outside world: range_error, overflow_error, underflow_error, system_error)
├── std::bad_alloc         (new failed)
├── std::bad_cast          (dynamic_cast on references)
├── std::bad_optional_access, std::bad_variant_access, std::bad_function_call
└── std::filesystem::filesystem_error, std::format_error ...
```
## Your own exceptions
Derive from `std::runtime_error` (or `logic_error`), pass a message to the base constructor, and add extra data members (error code, line number, device id). Build a small hierarchy for your domain so callers can catch at the right level.

`std::exception_ptr`, `std::current_exception()` and `std::rethrow_exception` carry exceptions between threads; `std::throw_with_nested` adds context.

## Examples

### Example 1: A custom exception hierarchy for a device driver  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <stdexcept>
#include <string>

class DeviceError : public std::runtime_error {
public:
    DeviceError(const std::string& device, const std::string& msg) : std::runtime_error(device + ": " + msg), device_(device) {}
    const std::string& device() const { return device_; }
private:
    std::string device_;
};

class TimeoutError : public DeviceError {
public:
    TimeoutError(const std::string& device, int ms) : DeviceError(device, "no reply in " + std::to_string(ms) + " ms"), ms_(ms) {}
    int milliseconds() const { return ms_; }
private:
    int ms_;
};

class ProtocolError : public DeviceError {
public:
    ProtocolError(const std::string& device, int code) : DeviceError(device, "protocol error code " + std::to_string(code)), code_(code) {}
    int code() const { return code_; }
private:
    int code_;
};

void query(const std::string& dev) {
    if (dev == "inverter") throw TimeoutError(dev, 500);
    if (dev == "bms") throw ProtocolError(dev, 0x83);
    if (dev == "relay") throw DeviceError(dev, "not powered");
}

int main() {
    for (std::string dev : {"meter", "inverter", "bms", "relay"}) {
        try {
            query(dev);
            std::cout << dev << ": ok\n";
        } catch (const TimeoutError& e) {
            std::cout << "retry later (" << e.milliseconds() << " ms): " << e.what() << '\n';
        } catch (const ProtocolError& e) {
            std::cout << "firmware issue, code 0x" << std::hex << e.code() << std::dec << ": " << e.what() << '\n';
        } catch (const DeviceError& e) {
            std::cout << "generic device problem on " << e.device() << ": " << e.what() << '\n';
        }
    }
}
```

### Example 2: Catching by base class, bad_alloc, bad_cast and other library exceptions  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <any>
#include <functional>
#include <iostream>
#include <new>
#include <optional>
#include <typeinfo>
#include <vector>

struct Base { virtual ~Base() = default; };
struct Derived : Base {};

int main() {
    try { std::vector<int> v; v.reserve(v.max_size() + 1); }
    catch (const std::length_error& e) { std::cout << "length_error: requested size too large\n"; (void)e; }
    try { Base b; Derived& d = dynamic_cast<Derived&>(b); (void)d; }
    catch (const std::bad_cast&) { std::cout << "bad_cast: a Base is not a Derived\n"; }
    try { std::optional<int> none; std::cout << none.value(); }
    catch (const std::bad_optional_access&) { std::cout << "bad_optional_access: value() on an empty optional\n"; }
    try { std::any a = 3.5; std::cout << std::any_cast<int>(a); }
    catch (const std::bad_any_cast&) { std::cout << "bad_any_cast: it holds a double, not an int\n"; }
    try { std::function<void()> empty; empty(); }
    catch (const std::bad_function_call&) { std::cout << "bad_function_call: calling an empty std::function\n"; }
    try { throw std::overflow_error("counter overflow"); }
    catch (const std::exception& e) { std::cout << "caught through the base class: " << e.what() << '\n'; }
}
```

### Example 3: Nested exceptions and exception_ptr  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

void loadConfig() { throw std::runtime_error("file 'grid.cfg' not found"); }

void startController() {
    try { loadConfig(); }
    catch (...) { std::throw_with_nested(std::runtime_error("controller failed to start")); }   // add context, keep the cause
}

void printNested(const std::exception& e, int depth = 0) {
    std::cout << std::string(static_cast<std::size_t>(depth) * 2, ' ') << "- " << e.what() << '\n';
    try { std::rethrow_if_nested(e); }
    catch (const std::exception& inner) { printNested(inner, depth + 1); }
}

int main() {
    try { startController(); }
    catch (const std::exception& e) { printNested(e); }
    std::exception_ptr saved;
    try { throw std::logic_error("stored for later"); }
    catch (...) { saved = std::current_exception(); }               // can be moved to another thread
    try { if (saved) std::rethrow_exception(saved); }
    catch (const std::exception& e) { std::cout << "rethrown later: " << e.what() << '\n'; }
}
```

## Practice

1. Create `BankError`, `InsufficientFunds` and `AccountLocked` exceptions with extra data.
2. Catch `std::bad_alloc` when allocating an absurd amount with `new`.
3. Use `throw_with_nested` across three function levels and print the chain.
4. Why should you catch exceptions by reference?

---

[⬅ Day 081](../Day-081-Exceptions-throw-try-catch-and-Stack-Unwinding/README.md) · [🏠 Home](../README.md) · [Day 083 ➡](../Day-083-Exception-Safety-noexcept-and-RAII/README.md)
