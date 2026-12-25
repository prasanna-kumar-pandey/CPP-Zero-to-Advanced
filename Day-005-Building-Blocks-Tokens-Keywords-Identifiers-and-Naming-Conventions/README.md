# Day 005 · Building Blocks: Tokens, Keywords, Identifiers and Naming Conventions

_Introduction_

## Tokens
The smallest units the compiler sees: **keywords** (`int`, `class`, `return`), **identifiers** (names you choose), **literals** (`42`, `3.14`, `'a'`, `"text"`), **operators** (`+`, `<<`, `::`), **punctuators** (`;`, `{}`).

## Rules for identifiers
- Letters, digits, `_`; cannot start with a digit; case-sensitive; not a keyword.
- Avoid names starting with `_` + capital or containing `__` (reserved for the implementation).

## Keywords (some of ~95)
`alignas auto bool break case catch char class concept const consteval constexpr constinit const_cast continue co_await decltype default delete do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long mutable namespace new noexcept nullptr operator private protected public requires return short signed sizeof static static_assert static_cast struct switch template this thread_local throw true try typedef typeid typename union unsigned using virtual void volatile while`

## Naming conventions (common style)
| Kind | Style | Example |
|------|-------|---------|
| variables, functions | camelCase or snake_case | `loadKw`, `load_kw` |
| types (class, struct, enum) | PascalCase | `Transformer` |
| constants | kConstant or UPPER_CASE | `kMaxLoad`, `MAX_LOAD` |
| macros | UPPER_CASE | `DEBUG_MODE` |
| member variables | trailing `_` or `m_` prefix | `rating_`, `m_rating` |
Be consistent; follow the style of your project (Google, LLVM, C++ Core Guidelines).

## Examples

### Example 1: Identifiers, keywords as values and the alternative operator spellings  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>

int main() {
    int loadKw = 45;              // camelCase
    int load_kw = 50;             // snake_case: a DIFFERENT variable
    int LoadKw = 55;              // case matters: also different
    double _temp = 1.5;           // allowed, but leading underscores are best avoided
    std::cout << loadKw << ' ' << load_kw << ' ' << LoadKw << ' ' << _temp << '\n';

    bool overload = loadKw > 40 and not (load_kw < 10);   // alternative tokens: and, or, not
    std::cout << std::boolalpha << "overload: " << overload << '\n';
    // int class = 5;   error: 'class' is a keyword
    // int 2fast = 1;   error: identifiers cannot start with a digit
}
```

### Example 2: Literals of every kind  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <string>

int main() {
    using namespace std::string_literals;
    std::cout << 42 << ' ' << 052 << ' ' << 0x2A << ' ' << 0b101010 << "  (decimal, octal, hex, binary)\n";
    std::cout << 1'000'000 << "  (digit separators)\n";
    std::cout << 3.14 << ' ' << 2.5e3 << ' ' << 1.6e-19 << ' ' << 3.0f << "  (floating point)\n";
    std::cout << 'A' << ' ' << '\x41' << ' ' << static_cast<int>('A') << "  (characters)\n";
    std::cout << "C-string" << ' ' << "std::string"s.size() << "  (string literals; s suffix makes std::string)\n";
    std::cout << true << ' ' << false << ' ' << (nullptr == nullptr) << "  (bool and nullptr)\n";
    std::cout << sizeof(42) << ' ' << sizeof(42L) << ' ' << sizeof(42LL) << ' ' << sizeof(42u) << "  (sizes of int, long, long long, unsigned)\n";
}
```

### Example 3: A neatly formatted program following a style guide  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>

namespace {

constexpr double kNominalVoltage = 230.0;   // constants: kPascalCase
constexpr double kTolerance = 0.10;

bool isVoltageOk(double volts) {            // functions: camelCase verbs
    const double deviation = (volts - kNominalVoltage) / kNominalVoltage;
    return deviation <= kTolerance && deviation >= -kTolerance;
}

}  // namespace

int main() {
    const double readings[] = {229.5, 255.0, 198.0, 241.3};
    for (double v : readings)
        std::cout << v << " V -> " << (isVoltageOk(v) ? "OK" : "OUT OF RANGE") << '\n';
}
```

## Practice

1. Which of these are valid identifiers: `_rating`, `3phase`, `phase3`, `my-var`, `int`, `Int`?
2. Print the number 255 in decimal, octal and hexadecimal using literals.
3. Rewrite a program of yours using one naming convention consistently.
4. Find out what the alternative tokens `bitand`, `xor` and `not_eq` mean.

---

[⬅ Day 004](../Day-004-How-C-Becomes-a-Program-Preprocessor-Compiler-and-Linker/README.md) · [🏠 Home](../README.md) · [Day 006 ➡](../Day-006-Variables-Initialization-and-auto/README.md)
