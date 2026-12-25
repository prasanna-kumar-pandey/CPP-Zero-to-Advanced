// Day 045 · shared_ptr, weak_ptr and Choosing Ownership
// A shared cache with weak_ptr entries
// Compile: g++ -std=c++20 -Wall -Wextra example_3.cpp -o example_3
// Run:     ./example_3      (Windows: example_3.exe)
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
