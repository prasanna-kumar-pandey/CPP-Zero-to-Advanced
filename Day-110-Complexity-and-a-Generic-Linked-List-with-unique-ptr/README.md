# Day 110 · Complexity and a Generic Linked List with unique_ptr

_Data Structures and Algorithms in C++_

## Big-O reminders
| Operation | vector | list | set/map | unordered_map |
|-----------|--------|------|---------|---------------|
| access by index | O(1) | O(n) | – | – |
| search | O(n) (O(log n) if sorted) | O(n) | O(log n) | O(1) avg |
| insert at end | O(1) amortised | O(1) | O(log n) | O(1) avg |
| insert in middle | O(n) | O(1) with iterator | – | – |

## Linked list with `std::unique_ptr`
Each node **owns** the next one: `std::unique_ptr<Node> next;` → no manual `delete`. Beware: a very long list destroyed recursively can overflow the stack — release nodes in a loop in the destructor.

Classic interview operations: push front/back, reverse, find middle (slow/fast pointers), detect cycle (Floyd), merge two sorted lists, remove the n-th node from the end.

## Examples

### Example 1: A template singly linked list owning its nodes  ([`example_1.cpp`](example_1.cpp))

```cpp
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
```

### Example 2: Merging two sorted lists and detecting a cycle (raw-pointer interview style)  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <vector>

struct Node { int val; Node* next; };

Node* merge(Node* a, Node* b) {
    Node dummy{0, nullptr};
    Node* tail = &dummy;
    while (a && b) {
        Node*& smaller = a->val <= b->val ? a : b;
        tail->next = smaller;
        tail = smaller;
        smaller = smaller->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}

bool hasCycle(const Node* head) {                       // Floyd's tortoise and hare
    const Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

int main() {
    std::vector<Node> pool(8);                          // nodes live in a vector: no new/delete needed
    int vals[] = {1, 4, 7, 9, 2, 3, 8, 10};
    for (std::size_t i = 0; i < 8; ++i) pool[i] = {vals[i], (i == 3 || i == 7) ? nullptr : &pool[i + 1]};
    Node* m = merge(&pool[0], &pool[4]);
    for (Node* p = m; p; p = p->next) std::cout << p->val << ' ';
    std::cout << "\ncycle? " << std::boolalpha << hasCycle(m) << '\n';
    pool[7].next = &pool[2];                            // create a cycle on purpose
    std::cout << "after linking the tail back: cycle? " << hasCycle(m) << '\n';
}
```

## Practice

1. Add `insertSorted` and `removeNthFromEnd` to the linked list.
2. Implement a doubly linked list with `unique_ptr` forward links and raw back links.
3. Check whether a list of chars is a palindrome in O(n) time and O(1) extra space.
4. Find the intersection node of two linked lists.

---

[⬅ Day 109](../Day-109-C-Idioms-pImpl-Type-Erasure-Scope-Guards-and-NVI/README.md) · [🏠 Home](../README.md) · [Day 111 ➡](../Day-111-Binary-Search-Trees-Traversals-and-a-Min-Heap-by-Hand/README.md)
