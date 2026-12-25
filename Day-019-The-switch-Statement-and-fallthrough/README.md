# Day 019 · The switch Statement and [[fallthrough]]

_Control Flow_

## switch
```cpp
switch (choice) {
    case 1: doA(); break;
    case 2:
    case 3: doBorC(); break;          // two labels share code
    default: invalid();
}
```
- Works with **integral and enum types** (int, char, enum) — not strings or doubles.
- Without `break`, execution **falls through**. Mark intentional fall-through with `[[fallthrough]];` (C++17) to silence `-Wimplicit-fallthrough`.
- Variables declared inside a case need their own block `{ }`.
- Switch with initializer (C++17): `switch (auto c = read(); c) { ... }`.
- Switching on an `enum class` with every enumerator listed lets `-Wswitch` warn when you add a new one.

## Examples

### Example 1: A menu-driven calculator with switch  ([`example_1.cpp`](example_1.cpp))

```cpp
// Input: 12 * 4
// Input: 9 / 0
// Input: 7 % 2
// Input: 2 ^ 10
#include <cmath>
#include <iostream>

int main() {
    double a, b;
    char op;
    while (std::cin >> a >> op >> b) {
        std::cout << a << ' ' << op << ' ' << b << " = ";
        switch (op) {
            case '+': std::cout << a + b; break;
            case '-': std::cout << a - b; break;
            case '*':
            case 'x': std::cout << a * b; break;
            case '/':
                if (b == 0) std::cout << "error: division by zero";
                else std::cout << a / b;
                break;
            case '^': std::cout << std::pow(a, b); break;
            default: std::cout << "unknown operator '" << op << "'";
        }
        std::cout << '\n';
    }
}
```

### Example 2: Intentional fall-through with [[fallthrough]]  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>

void startSequence(int fromStage) {
    std::cout << "starting from stage " << fromStage << ":";
    switch (fromStage) {
        case 1: std::cout << " precharge";   [[fallthrough]];
        case 2: std::cout << " close-main";  [[fallthrough]];
        case 3: std::cout << " sync-grid";   [[fallthrough]];
        case 4: std::cout << " ramp-power";  break;
        default: std::cout << " invalid stage";
    }
    std::cout << '\n';
}

int main() {
    for (int s = 1; s <= 5; ++s) startSequence(s);
}
```

### Example 3: switch on an enum class with an initializer  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <string>

enum class Relay { Idle, Pickup, Trip, Lockout };

Relay next(Relay r, double currentPu) {
    switch (r) {                                  // every enumerator handled: -Wswitch keeps us honest
        case Relay::Idle: return currentPu > 1.2 ? Relay::Pickup : Relay::Idle;
        case Relay::Pickup: return currentPu > 1.2 ? Relay::Trip : Relay::Idle;
        case Relay::Trip: return Relay::Lockout;
        case Relay::Lockout: return Relay::Lockout;
    }
    return r;
}

std::string name(Relay r) {
    switch (r) {
        case Relay::Idle: return "IDLE";
        case Relay::Pickup: return "PICKUP";
        case Relay::Trip: return "TRIP";
        case Relay::Lockout: return "LOCKOUT";
    }
    return "?";
}

int main() {
    Relay r = Relay::Idle;
    for (double i : {0.8, 1.5, 0.9, 1.6, 1.7, 0.5}) {
        r = next(r, i);
        std::cout << "current " << i << " pu -> " << name(r) << '\n';
    }
    switch (int code = static_cast<int>(r); code) {     // switch with initializer
        case 3: std::cout << "code 3: send a crew\n"; break;
        default: std::cout << "code " << code << '\n';
    }
}
```

## Practice

1. Print the name of a month from its number with a switch (with the number of days).
2. Convert a grade letter into points; let 'A' and 'a' share a case.
3. Write a vending-machine menu with switch inside a loop.
4. What happens if two cases have the same value?

---

[⬅ Day 018](../Day-018-Decisions-if-else-if-and-if-with-an-Initializer/README.md) · [🏠 Home](../README.md) · [Day 020 ➡](../Day-020-Loops-while-and-do-while/README.md)
