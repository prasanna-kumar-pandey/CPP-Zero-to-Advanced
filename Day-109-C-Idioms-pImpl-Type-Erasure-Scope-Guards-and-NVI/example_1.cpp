// Day 109 · C++ Idioms: pImpl, Type Erasure, Scope Guards and NVI
// Type erasure: a Drawable wrapper for unrelated types, and a scope guard
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Drawable {                                       // holds ANY type that has draw() const
public:
    template <typename T>
    Drawable(T obj) : self_(std::make_unique<Model<T>>(std::move(obj))) {}
    Drawable(const Drawable& o) : self_(o.self_->clone()) {}
    Drawable& operator=(Drawable o) { std::swap(self_, o.self_); return *this; }
    Drawable(Drawable&&) noexcept = default;
    void draw() const { self_->draw(); }
private:
    struct Concept { virtual ~Concept() = default; virtual void draw() const = 0; virtual std::unique_ptr<Concept> clone() const = 0; };
    template <typename T>
    struct Model : Concept {
        explicit Model(T o) : obj(std::move(o)) {}
        void draw() const override { obj.draw(); }
        std::unique_ptr<Concept> clone() const override { return std::make_unique<Model>(*this); }
        T obj;
    };
    std::unique_ptr<Concept> self_;
};

struct Resistor { double ohms; void draw() const { std::cout << "-[" << ohms << " ohm]-\n"; } };
struct Switch { bool closed; void draw() const { std::cout << (closed ? "-o--o-  (closed)\n" : "-o  o-  (open)\n"); } };

template <typename F>
class ScopeGuard {
public:
    explicit ScopeGuard(F f) : f_(std::move(f)) {}
    ~ScopeGuard() { if (active_) f_(); }
    void dismiss() { active_ = false; }
    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;
private:
    F f_;
    bool active_ = true;
};

int main() {
    std::vector<Drawable> circuit{Resistor{220}, Switch{false}, Resistor{1000}};   // no common base class needed
    circuit.push_back(Switch{true});
    for (const auto& part : circuit) part.draw();
    std::vector<std::string> log;
    {
        log.push_back("start transaction");
        ScopeGuard rollback([&] { log.push_back("rolled back"); });
        log.push_back("step 1 ok");
        bool step2ok = false;
        if (step2ok) rollback.dismiss();                  // only commit when everything worked
    }
    for (const auto& l : log) std::cout << l << '\n';
}
