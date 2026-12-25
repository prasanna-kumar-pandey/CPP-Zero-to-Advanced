// Day 036 · Classic Array Algorithms: Searching, Sorting and Problems
// Binary search, insertion sort and merge sort written by hand
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <vector>

int binarySearch(const std::vector<int>& a, int key) {
    int lo = 0, hi = static_cast<int>(a.size()) - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[static_cast<std::size_t>(mid)] == key) return mid;
        if (a[static_cast<std::size_t>(mid)] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

void insertionSort(std::vector<int>& a) {
    for (std::size_t i = 1; i < a.size(); ++i) {
        int key = a[i];
        std::size_t j = i;
        while (j > 0 && a[j - 1] > key) { a[j] = a[j - 1]; --j; }
        a[j] = key;
    }
}

void mergeSort(std::vector<int>& a, std::vector<int>& tmp, std::size_t lo, std::size_t hi) {    // [lo, hi)
    if (hi - lo < 2) return;
    std::size_t mid = lo + (hi - lo) / 2;
    mergeSort(a, tmp, lo, mid);
    mergeSort(a, tmp, mid, hi);
    std::size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) tmp[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    for (k = lo; k < hi; ++k) a[k] = tmp[k];
}

int main() {
    std::vector<int> a{64, 25, 12, 22, 11, 90, 3}, b = a;
    insertionSort(a);
    std::vector<int> tmp(b.size());
    mergeSort(b, tmp, 0, b.size());
    for (int x : a) std::cout << x << ' ';
    std::cout << "(insertion) | ";
    for (int x : b) std::cout << x << ' ';
    std::cout << "(merge)\nbinary search 22 -> index " << binarySearch(a, 22) << ", 50 -> " << binarySearch(a, 50) << '\n';
}
