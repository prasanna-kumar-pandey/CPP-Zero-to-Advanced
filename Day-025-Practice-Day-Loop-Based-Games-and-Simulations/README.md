# Day 025 · Practice Day: Loop-Based Games and Simulations

_Control Flow_

## Combining loops and decisions
1. A number-guessing game with a seeded random number (repeatable for testing; use `std::random_device` for real play).
2. A dice race between two players.
3. A temperature-controller simulation (on/off control with hysteresis).

## Examples

### Example 1: Number guessing game  ([`example_1.cpp`](example_1.cpp))

```cpp
// Input: 50
// Input: 25
// Input: 12
// Input: 6
// Input: 9
// Input: 7
// Input: 8
#include <iostream>
#include <random>

int main() {
    std::mt19937 gen(7);                                  // std::random_device{}() for a different number every run
    int secret = std::uniform_int_distribution<int>(1, 100)(gen);
    int tries = 0, lo = 1, hi = 100, g;
    std::cout << "Guess my number (1-100)\n";
    while (std::cin >> g) {
        ++tries;
        if (g == secret) { std::cout << g << ": correct in " << tries << " tries!\n"; return 0; }
        (g < secret ? lo : hi) = g < secret ? g + 1 : g - 1;
        std::cout << g << ": too " << (g < secret ? "low" : "high") << " (range " << lo << "-" << hi << ")\n";
    }
    std::cout << "gave up, it was " << secret << '\n';
}
```

### Example 2: A dice race to 30 with snakes on two squares  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <array>
#include <iostream>
#include <random>
#include <string>

int main() {
    std::mt19937 gen(11);
    std::uniform_int_distribution<int> dice(1, 6);
    std::array<std::string, 2> name{"Riya", "Kabir"};
    std::array<int, 2> pos{0, 0};
    for (int turn = 0;; ++turn) {
        int p = turn % 2, roll = dice(gen);
        pos[p] += roll;
        std::string note;
        if (pos[p] == 13 || pos[p] == 22) { pos[p] -= 8; note = " (snake! -8)"; }
        std::cout << "turn " << turn / 2 + 1 << ": " << name[p] << " rolls " << roll << " -> " << pos[p] << note << '\n';
        if (pos[p] >= 30) { std::cout << name[p] << " wins!\n"; break; }
    }
}
```

### Example 3: On/off temperature control with hysteresis  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <format>
#include <iostream>

int main() {
    double temp = 18.0, setPoint = 22.0, band = 1.0;
    bool heater = false;
    int switches = 0;
    for (int minute = 0; minute <= 90; ++minute) {
        bool before = heater;
        if (temp < setPoint - band) heater = true;           // switch on below 21
        else if (temp > setPoint + band) heater = false;     // switch off above 23
        if (heater != before) ++switches;
        temp += heater ? 0.25 : -0.12;                        // simple room model
        temp += (15.0 - temp) * 0.004;                        // heat loss to outside (15 C)
        if (minute % 10 == 0) std::cout << std::format("t={:2} min  T={:5.2f} C  heater {}\n", minute, temp, heater ? "ON " : "off");
    }
    std::cout << "heater switched " << switches << " times (the 2 C band prevents rapid switching)\n";
}
```

## Practice

1. Add "play again?" and a best score to the guessing game.
2. Make the dice race for 3 players read from input.
3. Try the controller with band 0.1 and count the switches.
4. Write a rock-paper-scissors game for 5 rounds.

---

[⬅ Day 024](../Day-024-Number-Programs-Primes-Sieve-GCD-Perfect-Numbers-and-Base-Conversion/README.md) · [🏠 Home](../README.md) · [Day 026 ➡](../Day-026-Functions-Declaration-Definition-and-Return-Values/README.md)
