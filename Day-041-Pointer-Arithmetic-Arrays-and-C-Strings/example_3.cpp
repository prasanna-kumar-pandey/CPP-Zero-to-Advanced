// Day 041 · Pointer Arithmetic, Arrays and C Strings
// Pointers as iterators: the same algorithm works for arrays and vectors
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <algorithm>
#include <iostream>
#include <vector>

template <typename It>
It findFirstAbove(It first, It last, double limit) {      // works with pointers AND iterators
    for (; first != last; ++first) if (*first > limit) return first;
    return last;
}

int main() {
    double arr[] = {12.5, 48.0, 63.2, 22.1};
    std::vector<double> vec{5.0, 7.5, 91.3, 12.0};
    double* p = findFirstAbove(arr, arr + 4, 50);
    auto it = findFirstAbove(vec.begin(), vec.end(), 50);
    std::cout << "array: " << *p << " at " << p - arr << ", vector: " << *it << " at " << it - vec.begin() << '\n';
    std::sort(arr, arr + 4);                                // standard algorithms take pointers too
    std::cout << "sorted array: " << arr[0] << ' ' << arr[1] << ' ' << arr[2] << ' ' << arr[3] << '\n';
}
