# Day 119 · Coding Problems II: Design Questions in C++

_Interview Preparation_

Design questions test classes, ownership and edge cases:
- **Implement a String class** — the rule of five, small-string buffers, `operator+`, `operator<<`.
- **Thread-safe singleton** — Meyers' singleton (`static` local) is thread-safe since C++11.
- **LRU cache** — `list` + `unordered_map` (shown in the STL practice day).
- **Rate limiter / token bucket**, **circular buffer**, **min-stack**, **parking lot**, **elevator**.
Talk through: requirements → interface → data structures → complexity → edge cases → tests.

## Examples

### Example 1: A String class with the rule of five  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cstring>
#include <iostream>
#include <utility>

class String {
public:
    String(const char* s = "") : size_(std::strlen(s)), data_(new char[size_ + 1]) { std::memcpy(data_, s, size_ + 1); }
    ~String() { delete[] data_; }
    String(const String& o) : size_(o.size_), data_(new char[size_ + 1]) { std::memcpy(data_, o.data_, size_ + 1); }
    String(String&& o) noexcept : size_(std::exchange(o.size_, 0)), data_(std::exchange(o.data_, nullptr)) {}
    String& operator=(String o) noexcept { swap(o); return *this; }     // copy-and-swap handles copy AND move
    void swap(String& o) noexcept { std::swap(size_, o.size_); std::swap(data_, o.data_); }
    std::size_t size() const { return size_; }
    const char* c_str() const { return data_ ? data_ : ""; }
    char& operator[](std::size_t i) { return data_[i]; }
    friend String operator+(const String& a, const String& b) {
        String r;
        delete[] r.data_;
        r.size_ = a.size_ + b.size_;
        r.data_ = new char[r.size_ + 1];
        std::memcpy(r.data_, a.c_str(), a.size_);
        std::memcpy(r.data_ + a.size_, b.c_str(), b.size_ + 1);
        return r;
    }
    friend bool operator==(const String& a, const String& b) { return std::strcmp(a.c_str(), b.c_str()) == 0; }
    friend std::ostream& operator<<(std::ostream& os, const String& s) { return os << s.c_str(); }
private:
    std::size_t size_;
    char* data_;
};

int main() {
    String a = "micro", b = "grid";
    String c = a + "-" + b;
    String d = c;                        // copy
    d[0] = 'M';
    String e = std::move(c);             // move: c is left empty
    std::cout << a << ' ' << b << " | " << d << " | " << e << " (" << e.size() << ") | moved-from: \"" << c << "\"\n";
    a = d;                               // copy assignment
    b = String("new");                   // move assignment
    std::cout << a << ' ' << b << ' ' << std::boolalpha << (a == d) << '\n';
}
```

### Example 2: Meyers' singleton, a min-stack and a token-bucket rate limiter  ([`example_2.cpp`](example_2.cpp))

```cpp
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
```

### Example 3: A parking-lot design with classes, enums and ownership  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

enum class Size { Bike, Car, Truck };

struct Vehicle { std::string plate; Size size; };

class Spot {
public:
    Spot(int id, Size s) : id_(id), size_(s) {}
    bool fits(const Vehicle& v) const { return !taken_ && static_cast<int>(v.size) <= static_cast<int>(size_); }
    void park(const Vehicle& v) { taken_ = v.plate; }
    void leave() { taken_.reset(); }
    int id() const { return id_; }
    bool free() const { return !taken_; }
private:
    int id_;
    Size size_;
    std::optional<std::string> taken_;
};

class ParkingLot {
public:
    explicit ParkingLot(const std::vector<Size>& layout) { for (std::size_t i = 0; i < layout.size(); ++i) spots_.emplace_back(static_cast<int>(i) + 1, layout[i]); }
    std::optional<int> enter(const Vehicle& v, int hour) {
        for (auto& s : spots_)                                   // smallest suitable spot first (spots are sorted by size)
            if (s.fits(v)) { s.park(v); tickets_[v.plate] = {s.id(), hour}; return s.id(); }
        return std::nullopt;
    }
    std::optional<int> exit(const std::string& plate, int hour) {
        auto it = tickets_.find(plate);
        if (it == tickets_.end()) return std::nullopt;
        spots_[static_cast<std::size_t>(it->second.first - 1)].leave();
        int fee = std::max(1, hour - it->second.second) * 20;
        tickets_.erase(it);
        return fee;
    }
    int freeSpots() const { int n = 0; for (const auto& s : spots_) n += s.free(); return n; }
private:
    std::vector<Spot> spots_;
    std::map<std::string, std::pair<int, int>> tickets_;         // plate -> (spot, entry hour)
};

int main() {
    ParkingLot lot({Size::Bike, Size::Bike, Size::Car, Size::Car, Size::Truck});
    std::vector<Vehicle> arrivals{{"HR07-B1", Size::Bike}, {"HR07-C1", Size::Car}, {"HR07-T1", Size::Truck}, {"HR07-C2", Size::Car}, {"HR07-C3", Size::Car}};
    for (const auto& v : arrivals) {
        auto spot = lot.enter(v, 9);
        std::cout << v.plate << (spot ? " -> spot " + std::to_string(*spot) : std::string(" -> lot full for this size")) << '\n';
    }
    std::cout << "free spots: " << lot.freeSpots() << '\n';
    std::cout << "HR07-C1 pays Rs " << *lot.exit("HR07-C1", 12) << '\n';
    std::cout << "unknown plate: " << (lot.exit("XX", 12) ? "paid" : "no ticket") << ", HR07-C3 now gets spot " << *lot.enter({"HR07-C3", Size::Car}, 12) << '\n';
}
```

## Practice

1. Implement a circular buffer class with `push`, `pop`, `full`, `empty`, and test it.
2. Design an elevator system for a 10-floor building (classes and their responsibilities).
3. Add small-string optimisation to the String class.
4. Design a library management system: books, members, loans, fines.

---

[⬅ Day 118](../Day-118-Coding-Problems-I-Arrays-Strings-Bits-and-Math/README.md) · [🏠 Home](../README.md)
