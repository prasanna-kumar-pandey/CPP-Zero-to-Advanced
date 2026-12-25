# Day 017 · Practice Day: Small Programs with the Basics

_Basics_

## Putting the basics together
Three complete programs using variables, input, operators, formatting and `<cmath>`:
1. An **EMI (loan) calculator** with a short amortisation table.
2. A **three-phase power calculator** for a motor.
3. A **unit converter** for common engineering quantities.

## Examples

### Example 1: EMI calculator with the first months of the schedule  ([`example_1.cpp`](example_1.cpp))

```cpp
// Input: 800000 9.5 60
#include <cmath>
#include <format>
#include <iostream>

int main() {
    double principal, annualRate;
    int months;
    std::cout << "loan amount, annual rate %, months: ";
    std::cin >> principal >> annualRate >> months;
    double r = annualRate / 12 / 100;
    double emi = principal * r * std::pow(1 + r, months) / (std::pow(1 + r, months) - 1);
    std::cout << std::format("\nEMI = Rs {:.2f}, total paid Rs {:.2f}, interest Rs {:.2f}\n", emi, emi * months, emi * months - principal);
    std::cout << std::format("{:>5} {:>12} {:>12} {:>14}\n", "month", "interest", "principal", "balance");
    double balance = principal;
    for (int m = 1; m <= 5; ++m) {
        double interest = balance * r, part = emi - interest;
        balance -= part;
        std::cout << std::format("{:>5} {:>12.2f} {:>12.2f} {:>14.2f}\n", m, interest, part, balance);
    }
}
```

### Example 2: Three-phase motor calculator  ([`example_2.cpp`](example_2.cpp))

```cpp
// Input: 415 11 0.86 0.91
#include <cmath>
#include <format>
#include <iostream>

int main() {
    double vLine, outputKw, pf, efficiency;
    std::cout << "line voltage, motor output kW, power factor, efficiency: ";
    std::cin >> vLine >> outputKw >> pf >> efficiency;
    double inputKw = outputKw / efficiency;
    double current = inputKw * 1000 / (std::sqrt(3.0) * vLine * pf);
    double kva = inputKw / pf, kvar = std::sqrt(kva * kva - inputKw * inputKw);
    double capKvar = inputKw * (std::tan(std::acos(pf)) - std::tan(std::acos(0.95)));
    std::cout << std::format("\ninput power {:.2f} kW, apparent power {:.2f} kVA, reactive {:.2f} kVAR\n", inputKw, kva, kvar);
    std::cout << std::format("line current {:.2f} A, losses {:.2f} kW\n", current, inputKw - outputKw);
    std::cout << std::format("capacitor needed to raise pf to 0.95: {:.2f} kVAR\n", capKvar);
}
```

### Example 3: Engineering unit converter  ([`example_3.cpp`](example_3.cpp))

```cpp
// Input: 3 7.5
#include <cmath>
#include <format>
#include <iostream>

int main() {
    std::cout << "1 kW -> HP   2 HP -> kW   3 kWh -> MJ   4 C -> F   5 power ratio -> dB\nchoice and value: ";
    int choice;
    double v;
    if (!(std::cin >> choice >> v)) { std::cout << "\ninvalid input\n"; return 1; }
    std::cout << '\n';
    if (choice == 1) std::cout << std::format("{} kW = {:.3f} HP\n", v, v / 0.7457);
    else if (choice == 2) std::cout << std::format("{} HP = {:.3f} kW\n", v, v * 0.7457);
    else if (choice == 3) std::cout << std::format("{} kWh = {:.2f} MJ\n", v, v * 3.6);
    else if (choice == 4) std::cout << std::format("{} C = {:.1f} F\n", v, v * 9 / 5 + 32);
    else if (choice == 5) std::cout << std::format("power ratio {} = {:.2f} dB\n", v, 10 * std::log10(v));
    else std::cout << "unknown choice\n";
}
```

## Practice

1. Add a total-interest-vs-tenure table (12, 24, 36, 60 months) to the EMI calculator.
2. Add star/delta starting current to the motor calculator.
3. Add pressure and torque conversions to the converter.
4. Write a BMI calculator with categories.

---

[⬅ Day 016](../Day-016-Math-Functions-and-Random-Numbers/README.md) · [🏠 Home](../README.md) · [Day 018 ➡](../Day-018-Decisions-if-else-if-and-if-with-an-Initializer/README.md)
