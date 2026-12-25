// Day 064 · Class Templates, CTAD and Member Templates
// A generic Stack class template
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

template <typename T>
class Stack {
public:
    void push(const T& x) { data_.push_back(x); }
    T pop();
    const T& top() const { if (data_.empty()) throw std::out_of_range("empty stack"); return data_.back(); }
    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }
private:
    std::vector<T> data_;
};

template <typename T>
T Stack<T>::pop() {                                   // defined outside the class
    if (data_.empty()) throw std::out_of_range("pop on empty stack");
    T x = data_.back();
    data_.pop_back();
    return x;
}

int main() {
    Stack<int> nums;
    for (int i = 1; i <= 5; ++i) nums.push(i * i);
    while (!nums.empty()) std::cout << nums.pop() << ' ';
    std::cout << '\n';
    Stack<std::string> history;
    history.push("home"); history.push("courses"); history.push("c++");
    std::cout << "back from " << history.pop() << " to " << history.top() << '\n';
    try { Stack<double>{}.pop(); } catch (const std::out_of_range& e) { std::cout << "error: " << e.what() << '\n'; }
}
