// Day 111 · Binary Search Trees, Traversals and a Min-Heap by Hand
// A generic BST with insert, search, delete, traversals and height
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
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
