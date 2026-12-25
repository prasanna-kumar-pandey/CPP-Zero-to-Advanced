// Day 033 · C-Style Arrays and std::array
// C arrays, decay to pointer and std::size
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
// WARNING EXPECTED: g++ warns that sizeof on an array parameter gives the pointer size, which is exactly the lesson here
#include <iostream>
#include <iterator>

double average(const int* data, std::size_t n) {          // the size must be passed separately
    double sum = 0;
    for (std::size_t i = 0; i < n; ++i) sum += data[i];
    return sum / static_cast<double>(n);
}

void showSize(const int arr[]) { std::cout << "inside function sizeof = " << sizeof(arr) << " (just a pointer)\n"; }

int main() {
    int marks[] = {72, 88, 95, 61, 79};
    std::cout << "sizeof(marks) = " << sizeof(marks) << ", elements = " << std::size(marks) << '\n';
    showSize(marks);
    std::cout << "average = " << average(marks, std::size(marks)) << '\n';
    int table[3][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    int diag = 0;
    for (int i = 0; i < 3; ++i) diag += table[i][i];
    std::cout << "diagonal sum = " << diag << ", element [2][3] = " << table[2][3] << '\n';
    // marks[5] = 1;   out of bounds: undefined behaviour, the sanitizer would report it
}
