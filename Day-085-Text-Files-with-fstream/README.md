# Day 085 · Text Files with fstream

_Files and Streams_

## Stream classes (`<fstream>`)
| Class | Purpose |
|-------|---------|
| `std::ofstream` | write |
| `std::ifstream` | read |
| `std::fstream` | both |
- Open modes: `std::ios::out` (truncate), `std::ios::app` (append), `std::ios::in`, `std::ios::binary`, `std::ios::trunc`, `std::ios::ate`.
- Always check: `if (!file) { ... }`. Files close automatically in the destructor (RAII), or call `.close()`.
- Read word by word (`file >> w`), line by line (`std::getline(file, line)`), or char by char (`file.get(c)`).
- **Stream states**: `good()`, `eof()`, `fail()`, `bad()`, `clear()`. Loop on the read itself: `while (std::getline(f, line))`, never `while (!f.eof())`.

## Examples

### Example 1: Writing, appending and reading a text log  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <fstream>
#include <iostream>
#include <string>

int main() {
    {
        std::ofstream out("events.log");                       // creates or truncates
        if (!out) { std::cerr << "cannot create file\n"; return 1; }
        out << "08:00 grid connected\n";
        out << "09:15 solar output 3.2 kW\n";
    }                                                           // closed here
    {
        std::ofstream app("events.log", std::ios::app);        // append mode
        app << "11:40 battery fully charged\n";
    }
    std::ifstream in("events.log");
    std::string line;
    int n = 0;
    while (std::getline(in, line)) std::cout << ++n << ": " << line << '\n';
    std::ifstream missing("does_not_exist.txt");
    std::cout << "opening a missing file fails: " << std::boolalpha << !missing << '\n';
}
```

### Example 2: Reading numbers and words, counting lines, words and characters  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ofstream("report.txt") << "Solar plant report\nDay one produced good energy\n\nThe inverter was fine\n";
    std::ifstream in("report.txt");
    std::size_t lines = 0, words = 0, chars = 0;
    for (std::string line; std::getline(in, line);) {
        ++lines;
        chars += line.size();
        std::istringstream ls(line);
        for (std::string w; ls >> w;) ++words;
    }
    std::cout << lines << " lines, " << words << " words, " << chars << " characters\n";

    std::ofstream("readings.txt") << "230.5 231.2 229.8\n232.0 bad 228.9\n";
    std::ifstream r("readings.txt");
    double v, sum = 0;
    int count = 0;
    while (true) {
        if (r >> v) { sum += v; ++count; }
        else if (r.eof()) break;
        else { r.clear(); std::string junk; r >> junk; std::cout << "skipped '" << junk << "'\n"; }   // recover from fail state
    }
    std::cout << count << " readings, average " << sum / count << '\n';
}
```

### Example 3: A simple to-do file: load, modify and save back  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> load(const std::string& path) {
    std::vector<std::string> items;
    std::ifstream in(path);
    for (std::string line; std::getline(in, line);) if (!line.empty()) items.push_back(line);
    return items;
}

void save(const std::string& path, const std::vector<std::string>& items) {
    std::ofstream out(path);
    for (const auto& s : items) out << s << '\n';
}

int main() {
    save("todo.txt", {"[ ] wire the DB", "[ ] test the RCCB", "[ ] label the circuits"});
    auto items = load("todo.txt");
    items[1] = "[x] test the RCCB";
    items.push_back("[ ] earth pit check");
    save("todo.txt", items);
    for (const auto& s : load("todo.txt")) std::cout << s << '\n';
}
```

## Practice

1. Copy a text file to another file line by line, adding line numbers.
2. Count how many times a given word appears in a file.
3. Read a file of marks and write the students who passed into `passed.txt`.
4. Why is `while (!f.eof())` a bug?

---

[⬅ Day 084](../Day-084-Error-Handling-without-Exceptions-optional-variant-any-and-expected/README.md) · [🏠 Home](../README.md) · [Day 086 ➡](../Day-086-Binary-Files-and-Serialisation/README.md)
