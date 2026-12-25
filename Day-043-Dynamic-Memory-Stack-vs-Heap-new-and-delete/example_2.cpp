// Day 043 · Dynamic Memory: Stack vs Heap, new and delete
// A hand-written dynamic array (to understand what std::vector does)
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <algorithm>
#include <iostream>

class IntArray {
public:
    IntArray() = default;
    ~IntArray() { delete[] data_; }
    IntArray(const IntArray&) = delete;              // copying is disabled to keep the example short
    IntArray& operator=(const IntArray&) = delete;

    void push_back(int x) {
        if (size_ == cap_) {
            std::size_t newCap = cap_ == 0 ? 2 : cap_ * 2;
            int* bigger = new int[newCap];
            std::copy(data_, data_ + size_, bigger);
            delete[] data_;
            data_ = bigger;
            cap_ = newCap;
            std::cout << "  grew to capacity " << cap_ << '\n';
        }
        data_[size_++] = x;
    }
    int operator[](std::size_t i) const { return data_[i]; }
    std::size_t size() const { return size_; }

private:
    int* data_ = nullptr;
    std::size_t size_ = 0, cap_ = 0;
};

int main() {
    IntArray a;
    for (int i = 1; i <= 9; ++i) a.push_back(i * i);
    std::cout << "elements:";
    for (std::size_t i = 0; i < a.size(); ++i) std::cout << ' ' << a[i];
    std::cout << "\n(the destructor frees the memory automatically)\n";
}
