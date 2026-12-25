// Day 064 · Class Templates, CTAD and Member Templates
// A fixed-capacity ring buffer for sensor samples
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
#include <array>
#include <iostream>
#include <optional>

template <typename T, std::size_t N>
class RingBuffer {
public:
    void push(const T& x) {
        data_[head_] = x;
        head_ = (head_ + 1) % N;
        if (size_ < N) ++size_;
    }
    std::optional<T> oldest() const { return size_ ? std::optional<T>(data_[(head_ + N - size_) % N]) : std::nullopt; }
    T average() const {
        T s{};
        for (std::size_t i = 0; i < size_; ++i) s += data_[i];
        return size_ ? s / static_cast<T>(size_) : T{};
    }
    std::size_t size() const { return size_; }
    static constexpr std::size_t capacity() { return N; }
private:
    std::array<T, N> data_{};
    std::size_t head_ = 0, size_ = 0;
};

int main() {
    RingBuffer<double, 4> last4;                          // moving average of the last 4 samples
    for (double v : {230.0, 231.0, 232.0, 229.0, 240.0, 241.0}) {
        last4.push(v);
        std::cout << "push " << v << " -> size " << last4.size() << ", oldest " << *last4.oldest() << ", average " << last4.average() << '\n';
    }
    std::cout << "capacity " << RingBuffer<int, 16>::capacity() << '\n';
}
