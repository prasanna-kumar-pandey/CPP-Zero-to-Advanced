# Day 088 · The std::filesystem Library

_Files and Streams_

`#include <filesystem>`, `namespace fs = std::filesystem;`
- `fs::path`: `/` operator to join, `filename()`, `stem()`, `extension()`, `parent_path()`, `replace_extension()`, works across Windows and Linux.
- Queries: `fs::exists`, `is_regular_file`, `is_directory`, `file_size`, `last_write_time`, `fs::current_path()`, `fs::temp_directory_path()`.
- Changes: `create_directory`, `create_directories`, `copy_file`, `rename`, `remove`, `remove_all`.
- Iteration: `fs::directory_iterator`, `fs::recursive_directory_iterator`.
- Errors throw `fs::filesystem_error`; overloads taking `std::error_code&` don't throw.

## Examples

### Example 1: Paths: joining and taking apart  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

int main() {
    fs::path project = "projects";
    fs::path file = project / "microgrid" / "data" / "load_2026.csv";
    std::cout << "full path:   " << file.string() << '\n'
              << "filename:    " << file.filename().string() << '\n'
              << "stem:        " << file.stem().string() << '\n'
              << "extension:   " << file.extension().string() << '\n'
              << "parent:      " << file.parent_path().string() << '\n';
    fs::path report = file;
    report.replace_extension(".txt");
    std::cout << "as txt:      " << report.string() << '\n';
    std::cout << "parts:";
    for (const auto& part : file) std::cout << " [" << part.string() << ']';
    std::cout << "\nis absolute? " << std::boolalpha << file.is_absolute() << '\n';
}
```

### Example 2: Creating folders and files, listing a directory tree and sizes  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <filesystem>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <set>
#include <string>

namespace fs = std::filesystem;

int main() {
    fs::path root = "site_data";
    fs::remove_all(root);                                          // start clean
    fs::create_directories(root / "2026" / "nov");
    fs::create_directories(root / "2026" / "dec");
    std::ofstream(root / "2026" / "nov" / "day01.csv") << "t,kw\n0,1.2\n1,1.4\n";
    std::ofstream(root / "2026" / "nov" / "day02.csv") << "t,kw\n0,0.9\n";
    std::ofstream(root / "2026" / "dec" / "notes.txt") << "inverter serviced";
    std::ofstream(root / "readme.md") << "# site data";
    std::set<std::string> lines;                                    // sorted so the output does not depend on the OS
    std::uintmax_t total = 0;
    for (const auto& e : fs::recursive_directory_iterator(root)) {
        std::string kind = e.is_directory() ? "dir " : "file";
        std::string size = e.is_regular_file() ? " " + std::to_string(e.file_size()) + " bytes" : "";
        if (e.is_regular_file()) total += e.file_size();
        lines.insert(kind + " " + fs::relative(e.path(), root).generic_string() + size);
    }
    for (const auto& l : lines) std::cout << l << '\n';
    std::cout << "total " << total << " bytes\n";
}
```

### Example 3: Copy, rename, remove and error handling with error_code  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <filesystem>
#include <fstream>
#include <iostream>
#include <system_error>

namespace fs = std::filesystem;

int main() {
    fs::path dir = "fs_demo";
    fs::remove_all(dir);
    fs::create_directory(dir);
    std::ofstream(dir / "config.ini") << "baud=9600\n";
    fs::copy_file(dir / "config.ini", dir / "config.bak");
    fs::rename(dir / "config.bak", dir / "config_2026.bak");
    std::cout << std::boolalpha << "backup exists: " << fs::exists(dir / "config_2026.bak") << ", old name exists: " << fs::exists(dir / "config.bak") << '\n';
    try {
        fs::copy_file(dir / "config.ini", dir / "config_2026.bak");    // already exists -> throws
    } catch (const fs::filesystem_error& e) {
        std::cout << "filesystem_error caught (file exists)\n";
    }
    std::error_code ec;
    auto size = fs::file_size(dir / "missing.txt", ec);                 // no exception, check ec
    std::cout << "file_size of a missing file: " << (ec ? "error: " + ec.message() : std::to_string(size)) << '\n';
    std::cout << "removed " << fs::remove_all(dir) << " entries\n";
}
```

## Practice

1. List all `.cpp` files under a folder recursively, with their sizes.
2. Write a tool that moves files into sub-folders by extension.
3. Find the largest file in a directory tree.
4. Delete all empty folders under a directory.

---

[⬅ Day 087](../Day-087-String-Streams-CSV-Processing-and-Stream-Manipulators/README.md) · [🏠 Home](../README.md) · [Day 089 ➡](../Day-089-std-chrono-Durations-Clocks-Time-Points-and-Calendars/README.md)
