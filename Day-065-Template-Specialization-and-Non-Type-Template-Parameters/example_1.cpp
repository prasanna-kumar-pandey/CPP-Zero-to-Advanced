// Day 065 · Template Specialization and Non-Type Template Parameters
// Full and partial specialization
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <string>
#include <vector>

template <typename T> struct TypeName { static std::string get() { return "unknown type"; } };
template <> struct TypeName<int> { static std::string get() { return "int"; } };
template <> struct TypeName<double> { static std::string get() { return "double"; } };
template <> struct TypeName<std::string> { static std::string get() { return "std::string"; } };
template <typename T> struct TypeName<T*> { static std::string get() { return "pointer to " + TypeName<T>::get(); } };
template <typename T> struct TypeName<std::vector<T>> { static std::string get() { return "vector of " + TypeName<T>::get(); } };

int main() {
    std::cout << TypeName<int>::get() << '\n'
              << TypeName<double*>::get() << '\n'
              << TypeName<std::vector<std::string>>::get() << '\n'
              << TypeName<std::vector<int*>>::get() << '\n'
              << TypeName<char>::get() << '\n';
}
