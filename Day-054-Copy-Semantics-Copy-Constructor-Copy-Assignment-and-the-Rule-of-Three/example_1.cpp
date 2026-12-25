// Day 054 · Copy Semantics: Copy Constructor, Copy Assignment and the Rule of Three
// The shallow-copy bug and a correct deep copy
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <algorithm>
#include <iostream>
#include <utility>

class Buffer {
public:
    explicit Buffer(std::size_t n) : size_(n), data_(new double[n]{}) {}
    ~Buffer() { delete[] data_; }
    Buffer(const Buffer& o) : size_(o.size_), data_(new double[o.size_]) {     // deep copy
        std::copy(o.data_, o.data_ + size_, data_);
        std::cout << "  deep copy of " << size_ << " values\n";
    }
    Buffer& operator=(Buffer o) {                    // copy-and-swap: o is already a copy
        swap(*this, o);
        return *this;
    }
    friend void swap(Buffer& a, Buffer& b) noexcept { std::swap(a.size_, b.size_); std::swap(a.data_, b.data_); }
    double& operator[](std::size_t i) { return data_[i]; }
    std::size_t size() const { return size_; }
private:
    std::size_t size_;
    double* data_;
};

int main() {
    Buffer a(4);
    a[0] = 230;
    Buffer b = a;          // copy constructor
    b[0] = 999;            // independent storage
    std::cout << "a[0] = " << a[0] << ", b[0] = " << b[0] << '\n';
    Buffer c(2);
    c = a;                 // copy assignment
    c = c;                 // self-assignment is safe with copy-and-swap
    std::cout << "c has " << c.size() << " values, c[0] = " << c[0] << '\n';
    // Without the user-written copy operations, a and b would share one array and both destructors would delete it.
}
