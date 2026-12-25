// Day 112 · Sorting Algorithms Implemented as Templates
// Insertion, merge, quick and heap sort as generic templates
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <functional>
#include <iostream>
#include <random>
#include <string>
#include <vector>

template <typename It, typename Cmp = std::less<>>
void insertionSort(It first, It last, Cmp cmp = {}) {
    for (It i = first; i != last; ++i)
        for (It j = i; j != first && cmp(*j, *std::prev(j)); --j) std::iter_swap(j, std::prev(j));
}

template <typename T, typename Cmp = std::less<>>
void mergeSort(std::vector<T>& v, std::size_t lo, std::size_t hi, std::vector<T>& tmp, Cmp cmp = {}) {
    if (hi - lo < 2) return;
    std::size_t mid = (lo + hi) / 2;
    mergeSort(v, lo, mid, tmp, cmp);
    mergeSort(v, mid, hi, tmp, cmp);
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) tmp[k++] = cmp(v[j], v[i]) ? v[j++] : v[i++];   // '<=' behaviour keeps it stable
    while (i < mid) tmp[k++] = v[i++];
    while (j < hi) tmp[k++] = v[j++];
    std::copy(tmp.begin() + static_cast<long>(lo), tmp.begin() + static_cast<long>(hi), v.begin() + static_cast<long>(lo));
}

template <typename It>
void quickSort(It first, It last) {
    if (last - first < 2) return;
    auto pivot = *(first + (last - first) / 2);
    It mid1 = std::partition(first, last, [&](const auto& x) { return x < pivot; });
    It mid2 = std::partition(mid1, last, [&](const auto& x) { return !(pivot < x); });   // three-way: handles duplicates
    quickSort(first, mid1);
    quickSort(mid2, last);
}

template <typename It>
void heapSort(It first, It last) { std::make_heap(first, last); std::sort_heap(first, last); }

int main() {
    std::mt19937 gen(9);
    std::vector<int> base(30);
    for (auto& x : base) x = static_cast<int>(gen() % 100);
    auto expected = base;
    std::sort(expected.begin(), expected.end());
    auto a = base, b = base, c = base, d = base;
    insertionSort(a.begin(), a.end());
    std::vector<int> tmp(b.size());
    mergeSort(b, 0, b.size(), tmp);
    quickSort(c.begin(), c.end());
    heapSort(d.begin(), d.end());
    std::cout << std::boolalpha << "insertion " << (a == expected) << ", merge " << (b == expected) << ", quick " << (c == expected) << ", heap " << (d == expected) << '\n';
    for (int x : expected) std::cout << x << ' ';
    std::vector<std::string> names{"Ravi", "Anu", "Sona", "Dev", "Ira"};
    insertionSort(names.begin(), names.end(), std::greater<>());
    std::cout << "\nnames descending:";
    for (const auto& n : names) std::cout << ' ' << n;
    std::cout << '\n';
}
