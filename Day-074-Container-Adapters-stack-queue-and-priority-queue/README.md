# Day 074 · Container Adapters: stack, queue and priority_queue

_The Standard Template Library_

Adapters wrap another container and expose a restricted interface:
| Adapter | Default container | Interface |
|---------|-------------------|-----------|
| `stack<T>` | `deque<T>` | `push`, `pop`, `top` (LIFO) |
| `queue<T>` | `deque<T>` | `push`, `pop`, `front`, `back` (FIFO) |
| `priority_queue<T>` | `vector<T>` | `push`, `pop`, `top` — largest first (a binary heap) |
- `pop()` returns nothing: read `top()`/`front()` first.
- Min-heap: `std::priority_queue<T, std::vector<T>, std::greater<T>>`; custom comparator for structs.
- Heap algorithms are also available directly: `std::make_heap`, `push_heap`, `pop_heap`.

## Examples

### Example 1: stack: balanced brackets and postfix evaluation  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <iostream>
#include <sstream>
#include <stack>
#include <string>

bool balanced(const std::string& s) {
    std::stack<char> st;
    const std::string open = "([{", close = ")]}";
    for (char c : s) {
        if (open.find(c) != std::string::npos) st.push(c);
        else if (auto p = close.find(c); p != std::string::npos) {
            if (st.empty() || st.top() != open[p]) return false;
            st.pop();
        }
    }
    return st.empty();
}

double postfix(const std::string& expr) {
    std::stack<double> st;
    std::istringstream in(expr);
    for (std::string tok; in >> tok;) {
        if (tok.size() == 1 && std::string("+-*/").find(tok[0]) != std::string::npos) {
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();
            st.push(tok[0] == '+' ? a + b : tok[0] == '-' ? a - b : tok[0] == '*' ? a * b : a / b);
        } else st.push(std::stod(tok));
    }
    return st.top();
}

int main() {
    for (std::string s : {"{[()()]}", "([)]", "((", "v*(i+r)-[p/q]"}) std::cout << s << " balanced? " << std::boolalpha << balanced(s) << '\n';
    std::cout << "5 1 2 + 4 * + 3 - = " << postfix("5 1 2 + 4 * + 3 -") << ", 230 10 * 0.9 * = " << postfix("230 10 * 0.9 *") << '\n';
}
```

### Example 2: queue: a print queue simulation  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <iostream>
#include <queue>
#include <string>

struct Job { std::string owner; int pages; };

int main() {
    std::queue<Job> printer;
    printer.push({"Asha", 12});
    printer.push({"Bilal", 3});
    printer.push({"Chirag", 25});
    printer.push({"Disha", 1});
    int clock = 0;
    while (!printer.empty()) {
        Job j = printer.front();
        printer.pop();
        clock += j.pages * 4;                              // 4 seconds per page
        std::cout << "t=" << clock << " s: printed " << j.pages << " pages for " << j.owner << ", " << printer.size() << " waiting\n";
    }
}
```

### Example 3: priority_queue: triage order, a min-heap and top-K  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

struct Patient { std::string name; int severity; int arrival; };
struct ByUrgency {
    bool operator()(const Patient& a, const Patient& b) const {      // returns true if a has LOWER priority
        if (a.severity != b.severity) return a.severity < b.severity;
        return a.arrival > b.arrival;
    }
};

int main() {
    std::priority_queue<Patient, std::vector<Patient>, ByUrgency> er;
    er.push({"Kabir", 3, 1}); er.push({"Leela", 9, 2}); er.push({"Manav", 5, 3}); er.push({"Nidhi", 9, 4}); er.push({"Ojas", 1, 5});
    while (!er.empty()) { const auto& p = er.top(); std::cout << "treat " << p.name << " (severity " << p.severity << ")\n"; er.pop(); }

    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;   // keep the 3 largest loads
    for (int x : {42, 87, 15, 66, 93, 28, 71, 55}) { minHeap.push(x); if (minHeap.size() > 3) minHeap.pop(); }
    std::cout << "top 3 loads:";
    while (!minHeap.empty()) { std::cout << ' ' << minHeap.top(); minHeap.pop(); }
    std::cout << '\n';
}
```

## Practice

1. Reverse a string using `std::stack<char>`.
2. Implement a queue with two stacks.
3. Merge k sorted vectors using a priority_queue.
4. Find the k-th largest element in a stream of numbers.

---

[⬅ Day 073](../Day-073-Unordered-Containers-and-Custom-Hash-Functions/README.md) · [🏠 Home](../README.md) · [Day 075 ➡](../Day-075-pair-tuple-Structured-Bindings-and-std-tie/README.md)
