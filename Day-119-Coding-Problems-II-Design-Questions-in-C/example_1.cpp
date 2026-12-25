// Day 119 · Coding Problems II: Design Questions in C++
// A String class with the rule of five
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <cstring>
#include <iostream>
#include <utility>

class String {
public:
    String(const char* s = "") : size_(std::strlen(s)), data_(new char[size_ + 1]) { std::memcpy(data_, s, size_ + 1); }
    ~String() { delete[] data_; }
    String(const String& o) : size_(o.size_), data_(new char[size_ + 1]) { std::memcpy(data_, o.data_, size_ + 1); }
    String(String&& o) noexcept : size_(std::exchange(o.size_, 0)), data_(std::exchange(o.data_, nullptr)) {}
    String& operator=(String o) noexcept { swap(o); return *this; }     // copy-and-swap handles copy AND move
    void swap(String& o) noexcept { std::swap(size_, o.size_); std::swap(data_, o.data_); }
    std::size_t size() const { return size_; }
    const char* c_str() const { return data_ ? data_ : ""; }
    char& operator[](std::size_t i) { return data_[i]; }
    friend String operator+(const String& a, const String& b) {
        String r;
        delete[] r.data_;
        r.size_ = a.size_ + b.size_;
        r.data_ = new char[r.size_ + 1];
        std::memcpy(r.data_, a.c_str(), a.size_);
        std::memcpy(r.data_ + a.size_, b.c_str(), b.size_ + 1);
        return r;
    }
    friend bool operator==(const String& a, const String& b) { return std::strcmp(a.c_str(), b.c_str()) == 0; }
    friend std::ostream& operator<<(std::ostream& os, const String& s) { return os << s.c_str(); }
private:
    std::size_t size_;
    char* data_;
};

int main() {
    String a = "micro", b = "grid";
    String c = a + "-" + b;
    String d = c;                        // copy
    d[0] = 'M';
    String e = std::move(c);             // move: c is left empty
    std::cout << a << ' ' << b << " | " << d << " | " << e << " (" << e.size() << ") | moved-from: \"" << c << "\"\n";
    a = d;                               // copy assignment
    b = String("new");                   // move assignment
    std::cout << a << ' ' << b << ' ' << std::boolalpha << (a == d) << '\n';
}
