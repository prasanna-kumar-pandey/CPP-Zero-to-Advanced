# Day 038 · string_view, Characters and String Streams

_Arrays and Strings_

## std::string_view (C++17)
A **non-owning view** (pointer + length) of characters: cheap to pass by value, works with string literals and `std::string` without copying. Has `substr`, `find`, `remove_prefix`, `starts_with`… but **it must not outlive** the text it points to.

## `<cctype>`
`isalpha`, `isdigit`, `isalnum`, `isspace`, `isupper`, `islower`, `ispunct`, `toupper`, `tolower` — pass `static_cast<unsigned char>(c)` to avoid undefined behaviour with negative chars.

## String streams (`<sstream>`)
- `std::istringstream` — read words/numbers from a string (parsing).
- `std::ostringstream` — build a string with `<<`.
- `std::getline(stream, field, ',')` — split by a delimiter.

## Examples

### Example 1: string_view: fast, read-only views  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

std::vector<std::string_view> split(std::string_view text, char sep) {
    std::vector<std::string_view> parts;
    while (true) {
        auto pos = text.find(sep);
        parts.push_back(text.substr(0, pos));
        if (pos == std::string_view::npos) break;
        text.remove_prefix(pos + 1);
    }
    return parts;
}

bool isMeterId(std::string_view s) { return s.starts_with("EM-") && s.size() == 6; }

int main() {
    std::string record = "EM-104,Sector 7,231.4,12.8,OK";
    for (auto p : split(record, ',')) std::cout << '[' << p << "] ";
    std::cout << '\n' << std::boolalpha << isMeterId("EM-104") << ' ' << isMeterId(record) << '\n';
    std::string_view v = "literal views need no allocation";
    std::cout << v.substr(0, 7) << " | size " << v.size() << '\n';
    // std::string_view bad = std::string("temp");   dangling: the temporary string dies at the end of the statement
}
```

### Example 2: Character classification: a password strength checker  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <cctype>
#include <format>
#include <iostream>
#include <string>

std::string check(const std::string& pw) {
    int up = 0, low = 0, dig = 0, sym = 0;
    for (char ch : pw) {
        auto c = static_cast<unsigned char>(ch);
        if (std::isupper(c)) ++up;
        else if (std::islower(c)) ++low;
        else if (std::isdigit(c)) ++dig;
        else if (!std::isspace(c)) ++sym;
    }
    int score = (pw.size() >= 8) + (up > 0) + (low > 0) + (dig > 0) + (sym > 0);
    return std::format("{:<14} U{} L{} D{} S{} -> {}", pw, up, low, dig, sym, score == 5 ? "STRONG" : score >= 3 ? "MEDIUM" : "WEAK");
}

int main() {
    for (std::string pw : {"abc", "password123", "Grid@2026", "NITK#ee77"}) std::cout << check(pw) << '\n';
    std::string text = "Attack at Dawn";
    for (char& c : text) {
        auto u = static_cast<unsigned char>(c);
        if (std::isalpha(u)) { char base = std::isupper(u) ? 'A' : 'a'; c = static_cast<char>(base + (c - base + 13) % 26); }
    }
    std::cout << "ROT13: " << text << '\n';
}
```

### Example 3: Parsing and building text with string streams  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
    std::istringstream in("R 231.4 12.5\nY 229.8 11.9\nB 232.1 13.2\n");
    std::string phase;
    double v, i, total = 0;
    while (in >> phase >> v >> i) {
        std::cout << phase << ": " << v * i << " VA\n";
        total += v * i;
    }
    std::ostringstream out;
    out << std::fixed << std::setprecision(1) << "total apparent power " << total / 1000 << " kVA";
    std::string report = out.str();
    std::cout << report << " (" << report.size() << " chars)\n";

    std::istringstream csv("2026-11-28,Sector 7,EM-104,412.5");
    std::vector<std::string> fields;
    for (std::string f; std::getline(csv, f, ',');) fields.push_back(f);
    std::cout << "fields: " << fields.size() << ", meter " << fields[2] << ", kWh " << std::stod(fields[3]) << '\n';

    std::string sentence = "  java   is   fast   and   c++   is   faster ";
    std::istringstream words(sentence);
    int n = 0;
    for (std::string w; words >> w;) ++n;
    std::cout << "word count: " << n << '\n';
}
```

## Practice

1. Split a sentence into words using `std::istringstream` and print the longest word.
2. Write `trim(std::string_view)` that returns a view without leading/trailing spaces.
3. Convert a vector of numbers to a comma-separated string with `std::ostringstream`.
4. Why can a `string_view` returned from a function be dangerous?

---

[⬅ Day 037](../Day-037-std-string-Creation-Operations-and-Searching/README.md) · [🏠 Home](../README.md) · [Day 039 ➡](../Day-039-Classic-String-Problems/README.md)
