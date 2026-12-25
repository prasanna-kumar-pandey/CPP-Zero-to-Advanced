// Day 111 · Binary Search Trees, Traversals and a Min-Heap by Hand
// A binary min-heap implemented on a vector
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class MinHeap {
public:
    void push(T x) {
        a_.push_back(std::move(x));
        for (std::size_t i = a_.size() - 1; i > 0 && a_[i] < a_[(i - 1) / 2]; i = (i - 1) / 2) std::swap(a_[i], a_[(i - 1) / 2]);   // sift up
    }
    T pop() {
        if (a_.empty()) throw std::out_of_range("empty heap");
        T top = std::move(a_.front());
        a_.front() = std::move(a_.back());
        a_.pop_back();
        for (std::size_t i = 0;;) {                                 // sift down
            std::size_t l = 2 * i + 1, r = l + 1, m = i;
            if (l < a_.size() && a_[l] < a_[m]) m = l;
            if (r < a_.size() && a_[r] < a_[m]) m = r;
            if (m == i) break;
            std::swap(a_[i], a_[m]);
            i = m;
        }
        return top;
    }
    bool empty() const { return a_.empty(); }
    const std::vector<T>& raw() const { return a_; }
private:
    std::vector<T> a_;
};

int main() {
    MinHeap<int> h;
    for (int x : {42, 7, 19, 3, 88, 25, 1, 64}) h.push(x);
    std::cout << "array layout:";
    for (int x : h.raw()) std::cout << ' ' << x;
    std::cout << "\npopping:";
    while (!h.empty()) std::cout << ' ' << h.pop();
    std::cout << '\n';
}
