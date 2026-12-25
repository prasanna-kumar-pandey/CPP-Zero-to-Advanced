// Day 061 · enum class, Nested Types, Composition and Aggregation
// Nested classes: a linked list with a private Node
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <memory>
#include <string>

class Playlist {
public:
    void add(std::string title, int seconds) {
        auto node = std::make_unique<Node>(Node{std::move(title), seconds, nullptr});
        Node* raw = node.get();
        if (!head_) head_ = std::move(node);
        else tail_->next = std::move(node);
        tail_ = raw;
        ++count_;
    }
    void print() const {
        int i = 1;
        for (const Node* n = head_.get(); n; n = n->next.get())
            std::cout << i++ << ". " << n->title << " (" << n->seconds / 60 << ':' << (n->seconds % 60 < 10 ? "0" : "") << n->seconds % 60 << ")\n";
    }
    int size() const { return count_; }
private:
    struct Node {                                   // nested type, invisible to users of Playlist
        std::string title;
        int seconds;
        std::unique_ptr<Node> next;
    };
    std::unique_ptr<Node> head_;
    Node* tail_ = nullptr;
    int count_ = 0;
};

int main() {
    Playlist p;
    p.add("Morning Raga", 412);
    p.add("Lo-fi Study", 185);
    p.add("Monsoon", 254);
    p.print();
    std::cout << p.size() << " songs\n";
}
