# Day 039 · Classic String Problems

_Arrays and Strings_

| Problem | Idea |
|---------|------|
| anagram | count letters in `std::array<int, 26>` |
| first non-repeating char | count, then scan again |
| longest substring without repeats | sliding window with last-seen positions |
| string compression | run-length encoding |
| longest common prefix | compare column by column |
| reverse words | split, reverse, join |
| palindromic substrings | expand around centres |

## Examples

### Example 1: Anagrams, first unique character and run-length compression  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <array>
#include <cctype>
#include <iostream>
#include <string>

bool anagram(const std::string& a, const std::string& b) {
    std::array<int, 26> count{};
    for (char c : a) if (std::isalpha(static_cast<unsigned char>(c))) ++count[static_cast<std::size_t>(std::tolower(static_cast<unsigned char>(c)) - 'a')];
    for (char c : b) if (std::isalpha(static_cast<unsigned char>(c))) --count[static_cast<std::size_t>(std::tolower(static_cast<unsigned char>(c)) - 'a')];
    for (int x : count) if (x != 0) return false;
    return true;
}

char firstUnique(const std::string& s) {
    std::array<int, 256> count{};
    for (unsigned char c : s) ++count[c];
    for (unsigned char c : s) if (count[c] == 1) return static_cast<char>(c);
    return '-';
}

std::string compress(const std::string& s) {
    std::string out;
    for (std::size_t i = 0; i < s.size();) {
        std::size_t j = i;
        while (j < s.size() && s[j] == s[i]) ++j;
        out += s[i] + std::to_string(j - i);
        i = j;
    }
    return out.size() < s.size() ? out : s;
}

int main() {
    std::cout << std::boolalpha << "listen/silent " << anagram("listen", "silent") << ", Dormitory/Dirty room " << anagram("Dormitory", "Dirty room") << '\n';
    std::cout << "first unique in \"swiss cheese\": " << firstUnique("swiss cheese") << '\n';
    std::cout << "compress aaabbbbcdd -> " << compress("aaabbbbcdd") << ", abc -> " << compress("abc") << '\n';
}
```

### Example 2: Sliding window and longest common prefix  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <array>
#include <iostream>
#include <string>
#include <vector>

std::string longestUnique(const std::string& s) {
    std::array<int, 256> last;
    last.fill(-1);
    int start = 0, bestStart = 0, bestLen = 0;
    for (int i = 0; i < static_cast<int>(s.size()); ++i) {
        auto c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
        if (last[c] >= start) start = last[c] + 1;
        last[c] = i;
        if (i - start + 1 > bestLen) { bestLen = i - start + 1; bestStart = start; }
    }
    return s.substr(static_cast<std::size_t>(bestStart), static_cast<std::size_t>(bestLen));
}

std::string commonPrefix(const std::vector<std::string>& w) {
    for (std::size_t i = 0; i < w[0].size(); ++i)
        for (const auto& s : w)
            if (i >= s.size() || s[i] != w[0][i]) return w[0].substr(0, i);
    return w[0];
}

int main() {
    for (std::string s : {"abcabcbb", "bbbbb", "pwwkew", "kurukshetra"}) std::cout << s << " -> " << longestUnique(s) << '\n';
    std::cout << "common prefix: " << commonPrefix({"transformer", "transmission", "transistor", "transit"}) << '\n';
}
```

### Example 3: Reversing words and the longest palindromic substring  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::string reverseWords(const std::string& s) {
    std::istringstream in(s);
    std::vector<std::string> words;
    for (std::string w; in >> w;) words.push_back(w);
    std::reverse(words.begin(), words.end());
    std::string out;
    for (std::size_t i = 0; i < words.size(); ++i) out += (i ? " " : "") + words[i];
    return out;
}

std::string longestPalindrome(const std::string& s) {
    std::size_t bestL = 0, bestLen = s.empty() ? 0 : 1;
    for (std::size_t c = 0; c < s.size(); ++c)
        for (std::size_t odd = 0; odd < 2; ++odd) {
            std::size_t l = c, r = c + odd;
            while (r < s.size() && s[l] == s[r]) {
                if (r - l + 1 > bestLen) { bestLen = r - l + 1; bestL = l; }
                if (l == 0) break;
                --l; ++r;
            }
        }
    return s.substr(bestL, bestLen);
}

int main() {
    std::cout << reverseWords("  C++  gives you   power and control ") << '\n';
    for (std::string s : {"babad", "forgeeksskeegfor", "abacdfgdcaba"}) std::cout << s << " -> " << longestPalindrome(s) << '\n';
}
```

## Practice

1. Check if two strings are isomorphic ("egg" and "add").
2. Remove adjacent duplicates repeatedly ("abbaca" → "ca").
3. Find all anagrams of a word in a list.
4. Implement `atoi` with overflow handling.

---

[⬅ Day 038](../Day-038-string-view-Characters-and-String-Streams/README.md) · [🏠 Home](../README.md) · [Day 040 ➡](../Day-040-Pointers-Addresses-Dereferencing-and-nullptr/README.md)
