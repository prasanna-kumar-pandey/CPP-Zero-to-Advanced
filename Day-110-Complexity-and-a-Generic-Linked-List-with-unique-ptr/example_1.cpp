// Day 110 · Complexity and a Generic Linked List with unique_ptr
// A template singly linked list owning its nodes
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <memory>
#include <optional>

template <typename T>
class LinkedList {
    struct Node {
        T value;
        std::unique_ptr<Node> next;
    };
public:
    LinkedList() = default;
    ~LinkedList() { while (head_) head_ = std::move(head_->next); }    // iterative: no deep recursion
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void pushFront(T v) { head_ = std::make_unique<Node>(Node{std::move(v), std::move(head_)}); ++size_; }
    void pushBack(T v) {
        auto* p = &head_;
        while (*p) p = &(*p)->next;
        *p = std::make_unique<Node>(Node{std::move(v), nullptr});
        ++size_;
    }
    std::optional<T> popFront() {
        if (!head_) return std::nullopt;
        T v = std::move(head_->value);
        head_ = std::move(head_->next);
        --size_;
        return v;
    }
    void reverse() {
        std::unique_ptr<Node> prev;
        while (head_) {
            auto next = std::move(head_->next);
            head_->next = std::move(prev);
            prev = std::move(head_);
            head_ = std::move(next);
        }
        head_ = std::move(prev);
    }
    const T* middle() const {                               // slow/fast pointer technique
        const Node *slow = head_.get(), *fast = head_.get();
        while (fast && fast->next) { slow = slow->next.get(); fast = fast->next->next.get(); }
        return slow ? &slow->value : nullptr;
    }
    bool removeFirst(const T& v) {
        for (auto* p = &head_; *p; p = &(*p)->next)
            if ((*p)->value == v) { *p = std::move((*p)->next); --size_; return true; }
        return false;
    }
    void print() const { for (auto* n = head_.get(); n; n = n->next.get()) std::cout << n->value << " -> "; std::cout << "null (size " << size_ << ")\n"; }
private:
    std::unique_ptr<Node> head_;
    std::size_t size_ = 0;
};

int main() {
    LinkedList<int> l;
    for (int i = 1; i <= 5; ++i) l.pushBack(i * 10);
    l.pushFront(5);
    l.print();
    std::cout << "middle: " << *l.middle() << '\n';
    l.reverse();
    l.print();
    l.removeFirst(30);
    std::cout << "popped " << *l.popFront() << '\n';
    l.print();
    LinkedList<int> huge;
    for (int i = 0; i < 200'000; ++i) huge.pushFront(i);    // destroyed safely without stack overflow
    std::cout << "a 200000-node list is destroyed safely\n";
}
