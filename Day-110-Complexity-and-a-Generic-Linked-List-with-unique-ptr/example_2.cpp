// Day 110 · Complexity and a Generic Linked List with unique_ptr
// Merging two sorted lists and detecting a cycle (raw-pointer interview style)
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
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
