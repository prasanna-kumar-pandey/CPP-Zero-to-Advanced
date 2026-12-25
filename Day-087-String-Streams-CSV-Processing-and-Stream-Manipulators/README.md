# Day 087 · String Streams, CSV Processing and Stream Manipulators

_Files and Streams_

- `std::istringstream` (read from a string), `std::ostringstream` (build a string), `std::stringstream` (both).
- Split a line on a delimiter: `std::getline(ss, field, ',')`.
- Manipulators (`<iomanip>`): `setw`, `setfill`, `left/right`, `fixed`, `scientific`, `setprecision`, `hex/dec/oct`, `showbase`, `boolalpha`, `std::quoted` (reads/writes text with quotes).
- Custom output for your types: `std::ostream& operator<<(std::ostream&, const T&)`; custom input with `operator>>` that sets `failbit` on bad data.
- `std::cin.ignore(n, '\n')` skips the rest of a line; `std::ws` skips whitespace.

## Examples

### Example 1: Parsing a CSV file into structs and writing a summary report  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Bill { std::string consumer, area; double units; };

int main() {
    std::ofstream("bills.csv") << "consumer,area,units\nC-101,North,245\nC-102,South,410.5\nC-103,North,98\nC-104,East,612\nC-105,South,bad\nC-106,East,330\n";
    std::ifstream in("bills.csv");
    std::string line;
    std::getline(in, line);                                    // header
    std::vector<Bill> bills;
    int lineNo = 1;
    while (std::getline(in, line)) {
        ++lineNo;
        std::istringstream ss(line);
        Bill b;
        std::string units;
        std::getline(ss, b.consumer, ',');
        std::getline(ss, b.area, ',');
        std::getline(ss, units);
        try { b.units = std::stod(units); bills.push_back(b); }
        catch (const std::exception&) { std::cout << "line " << lineNo << " skipped: bad units '" << units << "'\n"; }
    }
    std::map<std::string, std::pair<int, double>> byArea;
    for (const auto& b : bills) { byArea[b.area].first++; byArea[b.area].second += b.units; }
    std::ofstream rep("summary.txt");
    for (std::ostream* os : {static_cast<std::ostream*>(&std::cout), static_cast<std::ostream*>(&rep)}) {
        *os << std::left << std::setw(8) << "Area" << std::right << std::setw(6) << "Bills" << std::setw(10) << "Units" << '\n';
        for (const auto& [area, s] : byArea) *os << std::left << std::setw(8) << area << std::right << std::setw(6) << s.first << std::setw(10) << std::fixed << std::setprecision(1) << s.second << '\n';
    }
}
```

### Example 2: ostringstream for building text and std::quoted for fields with spaces  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ostringstream os;
    os << "P=" << std::fixed << std::setprecision(2) << 2823.625 << "W;pf=" << 0.8 << ";hex=" << std::hex << std::showbase << 255;
    std::string msg = os.str();
    std::cout << "built: " << msg << " (" << msg.size() << " chars)\n";

    std::stringstream ss;
    ss << std::quoted("Sector 7, Kurukshetra") << ' ' << std::quoted("Asha \"AJ\" Jain") << ' ' << 42;
    std::cout << "written: " << ss.str() << '\n';
    std::string place, name;
    int n;
    ss >> std::quoted(place) >> std::quoted(name) >> n;          // reads back with spaces and escaped quotes
    std::cout << "read back: [" << place << "] [" << name << "] [" << n << "]\n";
    std::istringstream in("  12   34\n56");
    int a, b, c;
    in >> a >> b >> std::ws >> c;
    std::cout << a + b + c << '\n';
}
```

### Example 3: Custom operator<< and operator>> with error checking  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <sstream>
#include <string>

struct Complex { double re = 0, im = 0; };

std::ostream& operator<<(std::ostream& os, const Complex& z) { return os << '(' << z.re << (z.im < 0 ? " - j" : " + j") << (z.im < 0 ? -z.im : z.im) << ')'; }

std::istream& operator>>(std::istream& is, Complex& z) {        // format: re,im
    double re, im;
    char comma;
    if (is >> re >> comma >> im && comma == ',') z = {re, im};
    else is.setstate(std::ios::failbit);                         // signal bad input like the standard types do
    return is;
}

int main() {
    std::istringstream in("3,4  -1.5,2  oops  5,-12");
    Complex z;
    while (true) {
        if (in >> z) std::cout << "read " << z << '\n';
        else if (in.eof()) break;
        else { in.clear(); std::string junk; in >> junk; std::cout << "bad token '" << junk << "'\n"; }
    }
}
```

## Practice

1. Read a CSV of students (name, marks...) and print the topper of each subject.
2. Format a table of 5 products with aligned columns using `setw`.
3. Write `operator>>` for a `Date` in `dd-mm-yyyy` format.
4. Convert a vector of doubles to a comma-separated string with `ostringstream`.

---

[⬅ Day 086](../Day-086-Binary-Files-and-Serialisation/README.md) · [🏠 Home](../README.md) · [Day 088 ➡](../Day-088-The-std-filesystem-Library/README.md)
