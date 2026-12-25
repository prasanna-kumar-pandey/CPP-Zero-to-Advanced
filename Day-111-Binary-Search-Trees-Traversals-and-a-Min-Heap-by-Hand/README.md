# Day 111 · Binary Search Trees, Traversals and a Min-Heap by Hand

_Data Structures and Algorithms in C++_

## Binary search tree (BST)
Left subtree < node < right subtree. Search/insert/delete O(h): O(log n) if balanced, O(n) if degenerate (sorted input). Balanced trees (AVL, red-black) keep h = O(log n) — `std::map` is one.

Traversals: **in-order** (sorted output), pre-order (copy a tree), post-order (delete a tree), **level-order** (BFS with a queue).

Deleting a node with two children: replace its value with the in-order successor (smallest of the right subtree).

## Binary heap
A complete tree stored in an array: parent `(i-1)/2`, children `2i+1`, `2i+2`. Push = sift up, pop = sift down, both O(log n). `std::priority_queue` is built on it.

## Examples

### Example 1: A generic BST with insert, search, delete, traversals and height  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <memory>
#include <queue>
#include <string>

template <typename K>
class Bst {
    struct Node { K key; std::unique_ptr<Node> left, right; };
public:
    bool insert(const K& k) { return insert(root_, k); }
    bool contains(const K& k) const {
        const Node* n = root_.get();
        while (n) { if (k == n->key) return true; n = k < n->key ? n->left.get() : n->right.get(); }
        return false;
    }
    void erase(const K& k) { erase(root_, k); }
    void inorder() const { inorder(root_.get()); std::cout << '\n'; }
    void levelOrder() const {
        std::queue<std::pair<const Node*, int>> q;
        if (root_) q.push({root_.get(), 0});
        int level = -1;
        while (!q.empty()) {
            auto [n, d] = q.front(); q.pop();
            if (d != level) { std::cout << (level >= 0 ? "\n" : "") << "  level " << d << ':'; level = d; }
            std::cout << ' ' << n->key;
            if (n->left) q.push({n->left.get(), d + 1});
            if (n->right) q.push({n->right.get(), d + 1});
        }
        std::cout << '\n';
    }
    int height() const { return height(root_.get()); }
private:
    static bool insert(std::unique_ptr<Node>& n, const K& k) {
        if (!n) { n = std::make_unique<Node>(Node{k, nullptr, nullptr}); return true; }
        if (k == n->key) return false;
        return insert(k < n->key ? n->left : n->right, k);
    }
    static void erase(std::unique_ptr<Node>& n, const K& k) {
        if (!n) return;
        if (k < n->key) erase(n->left, k);
        else if (n->key < k) erase(n->right, k);
        else if (!n->left) n = std::move(n->right);
        else if (!n->right) n = std::move(n->left);
        else {
            Node* succ = n->right.get();
            while (succ->left) succ = succ->left.get();
            n->key = succ->key;                          // copy the in-order successor up
            erase(n->right, succ->key);
        }
    }
    static void inorder(const Node* n) { if (!n) return; inorder(n->left.get()); std::cout << n->key << ' '; inorder(n->right.get()); }
    static int height(const Node* n) { return n ? 1 + std::max(height(n->left.get()), height(n->right.get())) : 0; }
    std::unique_ptr<Node> root_;
};

int main() {
    Bst<int> t;
    for (int k : {50, 30, 70, 20, 40, 60, 80, 35, 45}) t.insert(k);
    std::cout << "in-order: "; t.inorder();
    std::cout << "level order:\n"; t.levelOrder();
    std::cout << "height " << t.height() << ", contains 45? " << std::boolalpha << t.contains(45) << ", 55? " << t.contains(55) << '\n';
    t.erase(30);                                          // node with two children
    std::cout << "after erasing 30: "; t.inorder();
    Bst<std::string> words;
    for (std::string w : {"ohm", "volt", "ampere", "watt", "farad", "henry"}) words.insert(w);
    std::cout << "words in order: "; words.inorder();
    Bst<int> skewed;
    for (int i = 1; i <= 10; ++i) skewed.insert(i);
    std::cout << "sorted input makes a degenerate tree of height " << skewed.height() << '\n';
}
```

### Example 2: A binary min-heap implemented on a vector  ([`example_2.cpp`](example_2.cpp))

```cpp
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
```

## Practice

1. Check whether a binary tree is a valid BST.
2. Find the lowest common ancestor of two keys in a BST.
3. Print the k-th smallest element of a BST.
4. Implement heap sort with your MinHeap.

---

[⬅ Day 110](../Day-110-Complexity-and-a-Generic-Linked-List-with-unique-ptr/README.md) · [🏠 Home](../README.md) · [Day 112 ➡](../Day-112-Sorting-Algorithms-Implemented-as-Templates/README.md)
