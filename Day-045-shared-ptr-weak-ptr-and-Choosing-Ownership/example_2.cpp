// Day 045 · shared_ptr, weak_ptr and Choosing Ownership
// A reference cycle leak and the weak_ptr fix
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <memory>
#include <string>

struct Node {
    std::string name;
    std::shared_ptr<Node> next;          // owning link
    std::weak_ptr<Node> parent;          // non-owning back link breaks the cycle
    explicit Node(std::string n) : name(std::move(n)) {}
    ~Node() { std::cout << "  " << name << " freed\n"; }
};

int main() {
    {
        auto substation = std::make_shared<Node>("substation");
        auto feeder = std::make_shared<Node>("feeder");
        substation->next = feeder;
        feeder->parent = substation;     // with a shared_ptr here neither node would ever be freed
        if (auto p = feeder->parent.lock()) std::cout << "feeder's parent is " << p->name << " (use_count " << p.use_count() << ")\n";
    }
    std::cout << "both nodes were freed above\n";
    std::weak_ptr<Node> observer;
    {
        auto temp = std::make_shared<Node>("temporary");
        observer = temp;
        std::cout << "expired? " << std::boolalpha << observer.expired() << '\n';
    }
    std::cout << "expired after scope? " << observer.expired() << ", lock gives " << (observer.lock() ? "object" : "nullptr") << '\n';
}
