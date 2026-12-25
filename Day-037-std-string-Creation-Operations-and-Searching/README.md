# Day 037 · std::string: Creation, Operations and Searching

_Arrays and Strings_

## std::string
A **mutable**, dynamically sized sequence of `char` that manages its own memory (unlike C strings). Small strings live inside the object (**small string optimisation**).

| Task | Method |
|------|--------|
| size | `size()`/`length()`, `empty()` |
| access | `s[i]`, `s.at(i)`, `front()`, `back()` |
| join | `+`, `+=`, `append`, `push_back` |
| part | `substr(pos, len)` |
| search | `find`, `rfind`, `find_first_of`, `find_first_not_of` → index or `std::string::npos` |
| test | `starts_with`, `ends_with` (C++20), `contains` (C++23) |
| modify | `insert`, `erase`, `replace`, `clear`, `resize` |
| compare | `==`, `<`, `compare` |
| convert | `std::to_string`, `std::stoi`, `c_str()` (for C APIs) |
`std::string::npos` is the largest `size_t`: always compare `find` results with it.

## Examples

### Example 1: Building, comparing and accessing strings  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <string>

int main() {
    std::string first = "Prasanna", last = "Pandey";
    std::string full = first + " Kumar " + last;
    full += '!';
    std::cout << full << " (" << full.size() << " chars), first char " << full.front() << ", last " << full.back() << '\n';
    full.pop_back();
    std::string line(20, '=');
    std::cout << line << '\n' << full.substr(0, 8) << " | " << full.substr(full.size() - 6) << '\n';
    std::cout << std::boolalpha << "\"apple\" < \"banana\": " << (std::string("apple") < "banana") << ", compare: " << std::string("abc").compare("abd") << '\n';
    std::string s = "kurukshetra";
    for (char& c : s) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    std::cout << s << ", starts_with \"KURU\": " << s.starts_with("KURU") << ", ends_with \"RA\": " << s.ends_with("RA") << '\n';
    std::cout << "c_str for C functions: " << std::string("ok").c_str() << '\n';
}
```

### Example 2: Searching and replacing  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <string>

int main() {
    std::string text = "the transformer steps the voltage up and the current down";
    std::cout << "find \"the\": " << text.find("the") << ", rfind: " << text.rfind("the") << '\n';
    if (text.find("power") == std::string::npos) std::cout << "\"power\" not found (npos)\n";
    int count = 0;
    for (auto pos = text.find("the"); pos != std::string::npos; pos = text.find("the", pos + 1)) ++count;
    std::cout << "\"the\" occurs " << count << " times\n";

    std::string t = text;
    for (auto pos = t.find("the"); pos != std::string::npos; pos = t.find("the", pos + 1)) t.replace(pos, 3, "THE");
    std::cout << t << '\n';
    std::string path = "/home/student/notes/java/streams.md";
    std::cout << "file: " << path.substr(path.find_last_of('/') + 1) << ", extension: " << path.substr(path.find_last_of('.') + 1) << '\n';
    std::string padded = "   230 V   ";
    auto b = padded.find_first_not_of(' '), e = padded.find_last_not_of(' ');
    std::cout << "trimmed: [" << padded.substr(b, e - b + 1) << "]\n";
}
```

### Example 3: Editing strings: insert, erase, resize and a word-capitaliser  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <cctype>
#include <iostream>
#include <string>

std::string titleCase(std::string s) {
    bool start = true;
    for (char& c : s) {
        auto u = static_cast<unsigned char>(c);
        c = static_cast<char>(start ? std::toupper(u) : std::tolower(u));
        start = c == ' ';
    }
    return s;
}

int main() {
    std::string s = "Hello World";
    s.insert(5, ",");
    s.insert(s.size(), "!!!");
    std::cout << s << '\n';
    s.erase(s.size() - 2);
    s.erase(0, 7);
    std::cout << s << '\n';
    s.resize(3);
    std::cout << "resize(3): " << s << '\n';
    std::cout << titleCase("micro-grid ENERGY management system") << '\n';
    std::string number = "1234567";
    for (int i = static_cast<int>(number.size()) - 3; i > 0; i -= 3) number.insert(static_cast<std::size_t>(i), ",");
    std::cout << "with commas: " << number << '\n';
}
```

## Practice

1. Count vowels, consonants, digits and spaces in a sentence.
2. Check if a string is a palindrome ignoring case and spaces.
3. Replace every occurrence of a word with another.
4. Extract the domain from an email address.

---

[⬅ Day 036](../Day-036-Classic-Array-Algorithms-Searching-Sorting-and-Problems/README.md) · [🏠 Home](../README.md) · [Day 038 ➡](../Day-038-string-view-Characters-and-String-Streams/README.md)
