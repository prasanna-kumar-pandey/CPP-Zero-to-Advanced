// Day 041 · Pointer Arithmetic, Arrays and C Strings
// C strings by hand and with <cstring>
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <cstring>
#include <iostream>

std::size_t myStrlen(const char* s) {
    const char* p = s;
    while (*p) ++p;
    return static_cast<std::size_t>(p - s);
}

void myReverse(char* s) {
    char* l = s;
    char* r = s + myStrlen(s) - 1;
    while (l < r) { char t = *l; *l++ = *r; *r-- = t; }
}

int main() {
    char name[32] = "transformer";
    std::cout << "length " << myStrlen(name) << " (strlen " << std::strlen(name) << ")\n";
    myReverse(name);
    std::cout << "reversed: " << name << '\n';
    char buffer[16];
    std::strncpy(buffer, "a very long text that does not fit", sizeof buffer - 1);
    buffer[sizeof buffer - 1] = '\0';                     // strncpy may not terminate: do it yourself
    std::cout << "truncated safely: " << buffer << '\n';
    std::cout << "strcmp(\"abc\", \"abd\") = " << std::strcmp("abc", "abd") << " (negative: less)\n";
}
