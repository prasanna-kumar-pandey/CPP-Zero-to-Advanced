# Day 004 · How C++ Becomes a Program: Preprocessor, Compiler and Linker

_Introduction_

## The four stages
```
hello.cpp --preprocessor--> hello.ii --compiler--> hello.s --assembler--> hello.o --linker--> hello(.exe)
```
| Stage | What happens | See it with |
|-------|--------------|-------------|
| Preprocessing | `#include` pasted, macros expanded, `#if` decided | `g++ -E hello.cpp` |
| Compilation | C++ → assembly; syntax and type errors appear here | `g++ -S hello.cpp` |
| Assembly | assembly → machine code object file | `g++ -c hello.cpp` |
| Linking | joins object files and libraries; "undefined reference" errors appear here | `g++ a.o b.o -o app` |

## Separate compilation
Each `.cpp` file is a **translation unit** compiled on its own. Headers (`.h`/`.hpp`) contain **declarations**; one `.cpp` contains the **definition**. The **One Definition Rule (ODR)**: a function or variable may be defined only once in the program.

## Kinds of errors
1. **Compile-time** (syntax, types) — the compiler stops.
2. **Link-time** (missing or duplicate definitions).
3. **Run-time** (crashes, wrong results, undefined behaviour).

## Examples

### A header with declarations  ([`energy.h`](energy.h))

```cpp
#pragma once                       // include this header only once per translation unit

double energyKwh(double watts, double hours);
double billRupees(double units);
```

### The implementation file  ([`energy.cpp`](energy.cpp))

```cpp
#include "energy.h"

double energyKwh(double watts, double hours) { return watts * hours / 1000.0; }

double billRupees(double units) {
    return units <= 100 ? units * 3.0 : 300.0 + (units - 100) * 6.5;
}
```

### The main program, compiled and linked together  ([`main.cpp`](main.cpp))

```cpp
// Compile: g++ main.cpp energy.cpp -o energy
#include <iostream>
#include "energy.h"

int main() {
    double units = energyKwh(1500, 5) * 30 + energyKwh(150, 24) * 30;   // AC + fridge for a month
    std::cout << "monthly units: " << units << " kWh, bill Rs " << billRupees(units) << '\n';
    std::cout << "built from two translation units: main.cpp and energy.cpp\n";
    std::cout << "try: g++ -c energy.cpp  then  g++ main.cpp energy.o -o energy\n";
}
```

## Practice

1. Run `g++ -E` on a tiny program and count how many lines `#include <iostream>` adds.
2. Remove `energy.cpp` from the compile command and read the linker error.
3. Define the same function in two `.cpp` files. What error do you get?
4. Add a third function in a new file and update the build command.

---

[⬅ Day 003](../Day-003-Your-First-Program-Structure-Namespaces-and-Output/README.md) · [🏠 Home](../README.md) · [Day 005 ➡](../Day-005-Building-Blocks-Tokens-Keywords-Identifiers-and-Naming-Conventions/README.md)
