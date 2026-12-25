// Day 043 · Dynamic Memory: Stack vs Heap, new and delete
// Stack vs heap allocation
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
#include <iostream>

struct Transformer {
    double ratingKva;
    explicit Transformer(double r) : ratingKva(r) { std::cout << "  constructed " << r << " kVA\n"; }
    ~Transformer() { std::cout << "  destroyed " << ratingKva << " kVA\n"; }
};

int main() {
    std::cout << "block begins\n";
    {
        Transformer onStack(100);                    // destroyed automatically at the end of the block
        Transformer* onHeap = new Transformer(250);  // lives until delete
        std::cout << "  using both: " << onStack.ratingKva + onHeap->ratingKva << " kVA\n";
        delete onHeap;                               // forget this and the memory leaks
    }
    std::cout << "block ended\n";
    int n = 5;
    double* readings = new double[static_cast<std::size_t>(n)]{230, 231, 229, 232, 230};   // size known only at run time
    double sum = 0;
    for (int i = 0; i < n; ++i) sum += readings[i];
    std::cout << "average " << sum / n << '\n';
    delete[] readings;                               // arrays: delete[]
}
