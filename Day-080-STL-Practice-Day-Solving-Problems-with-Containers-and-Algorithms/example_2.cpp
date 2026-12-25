// Day 080 · STL Practice Day: Solving Problems with Containers and Algorithms
// An O(1) LRU cache with list and unordered_map
// Compile: g++ -std=c++20 -Wall -Wextra example_2.cpp -o example_2
// Run:     ./example_2      (Windows: example_2.exe)
#include <iostream>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>

class LruCache {
public:
    explicit LruCache(std::size_t cap) : cap_(cap) {}
    std::optional<std::string> get(const std::string& key) {
        auto it = index_.find(key);
        if (it == index_.end()) return std::nullopt;
        items_.splice(items_.begin(), items_, it->second);          // move to the front in O(1)
        return it->second->second;
    }
    void put(const std::string& key, std::string value) {
        if (auto it = index_.find(key); it != index_.end()) {
            it->second->second = std::move(value);
            items_.splice(items_.begin(), items_, it->second);
            return;
        }
        if (items_.size() == cap_) { index_.erase(items_.back().first); items_.pop_back(); }   // evict the least recently used
        items_.emplace_front(key, std::move(value));
        index_[key] = items_.begin();
    }
    void print() const { for (const auto& [k, v] : items_) std::cout << k << ' '; std::cout << "(most recent first)\n"; }
private:
    std::size_t cap_;
    std::list<std::pair<std::string, std::string>> items_;
    std::unordered_map<std::string, std::list<std::pair<std::string, std::string>>::iterator> index_;
};

int main() {
    LruCache c(3);
    c.put("/home", "<home>"); c.put("/courses", "<courses>"); c.put("/cpp", "<c++ notes>");
    c.get("/home");
    c.put("/python", "<python>");                                   // evicts /courses
    c.print();
    std::cout << "/courses cached? " << (c.get("/courses") ? "yes" : "no") << ", /cpp -> " << *c.get("/cpp") << '\n';
}
