# Day 061 · enum class, Nested Types, Composition and Aggregation

_Object-Oriented Programming_

## enum class (scoped enums)
```cpp
enum class Phase : std::uint8_t { R, Y, B };   // scoped, strongly typed, chosen underlying type
Phase p = Phase::Y;
int n = static_cast<int>(p);                    // no implicit conversion to int
```
Better than plain `enum`: names don't leak into the surrounding scope, no accidental comparisons with ints. `using enum Phase;` (C++20) brings the names into a scope (e.g. inside a switch).

## Nested types
Classes, enums and aliases can be declared inside a class (`Tree::Node`, `Map::iterator`) to group helpers with their owner.

## Relationships
| Relationship | C++ form |
|--------------|----------|
| composition (owns, same lifetime) | member object or `std::unique_ptr` member |
| aggregation (uses, independent lifetime) | pointer/reference or `std::shared_ptr`/`weak_ptr` |
| association | function parameter, pointer |
Prefer **composition over inheritance** to build flexible designs.

## Examples

### Example 1: enum class with switch, using enum and conversion helpers  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <array>
#include <cstdint>
#include <iostream>
#include <string_view>

enum class Tariff : std::uint8_t { Domestic, Commercial, Industrial, Agriculture };

constexpr std::array<std::string_view, 4> kNames{"Domestic", "Commercial", "Industrial", "Agriculture"};
constexpr std::string_view name(Tariff t) { return kNames[static_cast<std::size_t>(t)]; }

double bill(Tariff t, double units) {
    switch (t) {
        using enum Tariff;                        // C++20: no need to write Tariff:: in every case
        case Domestic: return 100 + units * 4.5;
        case Commercial: return 250 + units * 7.8;
        case Industrial: return 1200 + units * 6.9;
        case Agriculture: return units * 1.2;
    }
    return 0;
}

int main() {
    for (int i = 0; i < 4; ++i) {
        auto t = static_cast<Tariff>(i);
        std::cout << name(t) << ": 500 units -> Rs " << bill(t, 500) << '\n';
    }
    // if (Tariff::Domestic == 0) {}   error: no comparison between enum class and int
    std::cout << "sizeof(Tariff) = " << sizeof(Tariff) << " byte\n";
}
```

### Example 2: Nested classes: a linked list with a private Node  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>

class Playlist {
public:
    void add(std::string title, int seconds) {
        auto node = std::make_unique<Node>(Node{std::move(title), seconds, nullptr});
        Node* raw = node.get();
        if (!head_) head_ = std::move(node);
        else tail_->next = std::move(node);
        tail_ = raw;
        ++count_;
    }
    void print() const {
        int i = 1;
        for (const Node* n = head_.get(); n; n = n->next.get())
            std::cout << i++ << ". " << n->title << " (" << n->seconds / 60 << ':' << (n->seconds % 60 < 10 ? "0" : "") << n->seconds % 60 << ")\n";
    }
    int size() const { return count_; }
private:
    struct Node {                                   // nested type, invisible to users of Playlist
        std::string title;
        int seconds;
        std::unique_ptr<Node> next;
    };
    std::unique_ptr<Node> head_;
    Node* tail_ = nullptr;
    int count_ = 0;
};

int main() {
    Playlist p;
    p.add("Morning Raga", 412);
    p.add("Lo-fi Study", 185);
    p.add("Monsoon", 254);
    p.print();
    std::cout << p.size() << " songs\n";
}
```

### Example 3: Composition over inheritance: swapping a strategy object at run time  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <format>
#include <iostream>
#include <memory>
#include <string>

struct PowerSource {
    virtual ~PowerSource() = default;
    virtual std::string type() const = 0;
    virtual double costPerKm() const = 0;
};
struct PetrolEngine : PowerSource { std::string type() const override { return "petrol"; } double costPerKm() const override { return 105.0 / 16; } };
struct ElectricMotor : PowerSource { std::string type() const override { return "electric"; } double costPerKm() const override { return 8.0 * 0.15; } };

class Car {                                          // HAS-A power source (composition)
public:
    Car(std::string model, std::unique_ptr<PowerSource> p) : model_(std::move(model)), power_(std::move(p)) {}
    void convert(std::unique_ptr<PowerSource> p) { power_ = std::move(p); }
    std::string trip(double km) const { return std::format("{} ({}): {:.0f} km costs Rs {:.2f}", model_, power_->type(), km, km * power_->costPerKm()); }
private:
    std::string model_;
    std::unique_ptr<PowerSource> power_;
};

int main() {
    Car car("Hatchback", std::make_unique<PetrolEngine>());
    std::cout << car.trip(1200) << '\n';
    car.convert(std::make_unique<ElectricMotor>());   // impossible if Car inherited from PetrolCar
    std::cout << car.trip(1200) << '\n';
}
```

## Practice

1. Create `enum class Day` and a function returning whether it is a weekend.
2. Add an iterator class nested inside the Playlist.
3. Model a `Computer` composed of `Cpu`, `Ram` and `Storage`.
4. Rewrite a `Square : Rectangle` design with composition.

---

[⬅ Day 060](../Day-060-RTTI-dynamic-cast-and-typeid-and-Alternatives-with-std-variant/README.md) · [🏠 Home](../README.md) · [Day 062 ➡](../Day-062-OOP-Practice-Day-A-Smart-Home-Energy-Manager/README.md)
