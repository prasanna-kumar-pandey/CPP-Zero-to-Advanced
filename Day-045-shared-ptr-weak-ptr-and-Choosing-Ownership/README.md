# Day 045 · shared_ptr, weak_ptr and Choosing Ownership

_Pointers and Memory_

## std::shared_ptr<T>
- **Shared ownership** with a reference count; the object is deleted when the **last** shared_ptr goes away.
- Create with `std::make_shared<T>(...)` (one allocation for the object and the control block).
- `use_count()` shows the count. Copying increments it (atomically → small cost).

## The cycle problem and std::weak_ptr
Two objects holding shared_ptrs to each other never reach count 0 → **leak**. Break cycles with `std::weak_ptr`: a non-owning reference; `lock()` gives a shared_ptr if the object still exists.

## Which to use?
| Situation | Choose |
|-----------|--------|
| single owner (most cases) | `std::unique_ptr` or a plain member/value |
| truly shared lifetime (caches, graphs, async callbacks) | `std::shared_ptr` |
| observe something owned elsewhere, may expire | `std::weak_ptr` |
| non-owning access that can't expire during the call | raw pointer `T*` or reference `T&` |

## Examples

### Example 1: shared_ptr reference counting  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct Tariff {
    std::string name;
    double rate;
    ~Tariff() { std::cout << "  tariff " << name << " deleted\n"; }
};

struct Consumer {
    std::string id;
    std::shared_ptr<Tariff> tariff;               // many consumers share one tariff object
};

int main() {
    auto domestic = std::make_shared<Tariff>("domestic", 4.5);   // C++20: aggregates can be built with ( )
    std::cout << "use_count after create: " << domestic.use_count() << '\n';
    std::vector<Consumer> consumers{{"C-1", domestic}, {"C-2", domestic}, {"C-3", domestic}};
    std::cout << "use_count with 3 consumers: " << domestic.use_count() << '\n';
    domestic->rate = 4.75;                        // all consumers see the change
    std::cout << "C-2 rate: " << consumers[1].tariff->rate << '\n';
    domestic.reset();
    std::cout << "after main's pointer reset: " << consumers[0].tariff.use_count() << '\n';
    consumers.clear();                            // last owner gone -> deleted
    std::cout << "end of main\n";
}
```

### Example 2: A reference cycle leak and the weak_ptr fix  ([`example_2.cpp`](example_2.cpp))

```cpp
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
```

### Example 3: A shared cache with weak_ptr entries  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <iostream>
#include <map>
#include <memory>
#include <string>

struct Image {
    std::string file;
    explicit Image(std::string f) : file(std::move(f)) { std::cout << "  loading " << file << " from disk\n"; }
};

class ImageCache {
public:
    std::shared_ptr<Image> get(const std::string& file) {
        if (auto existing = cache_[file].lock()) return existing;      // still alive somewhere: reuse it
        auto fresh = std::make_shared<Image>(file);
        cache_[file] = fresh;                                          // the cache does not keep it alive
        return fresh;
    }
private:
    std::map<std::string, std::weak_ptr<Image>> cache_;
};

int main() {
    ImageCache cache;
    auto a = cache.get("single_line_diagram.png");
    auto b = cache.get("single_line_diagram.png");                    // no second load
    std::cout << "same object: " << std::boolalpha << (a == b) << ", use_count " << a.use_count() << '\n';
    a.reset();
    b.reset();                                                         // nobody uses it: freed
    auto c = cache.get("single_line_diagram.png");                    // loaded again
    std::cout << "loaded again after it was released: " << (c != nullptr) << '\n';
}
```

## Practice

1. Build a tree where children are `shared_ptr` and parents are `weak_ptr`.
2. Print `use_count()` while passing a `shared_ptr` by value and by const reference.
3. When is `std::shared_ptr` the wrong choice?
4. Convert a `unique_ptr` into a `shared_ptr`.

---

[⬅ Day 044](../Day-044-RAII-and-Smart-Pointers-unique-ptr/README.md) · [🏠 Home](../README.md) · [Day 046 ➡](../Day-046-Memory-Layout-Alignment-and-Debugging-Memory-Errors/README.md)
