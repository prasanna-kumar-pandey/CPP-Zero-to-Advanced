# Day 052 · Operator Overloading I: Arithmetic, Comparison and the Spaceship Operator

_Object-Oriented Programming_

## Rules
- Overload operators to make user types feel natural: `a + b` for complex numbers, `m1 * m2` for matrices, `p1 < p2` for sorting.
- Can't create new operators, change precedence, or overload `::`, `.`, `.*`, `?:`, `sizeof`.
- Keep the meaning intuitive.

## Member vs free function
- Compound assignment (`+=`) as a **member** returning `*this` by reference.
- Binary `+` as a **free function** implemented with `+=` (allows `2.0 + x` with implicit conversions).

## Comparison (C++20)
`auto operator<=>(const T&) const = default;` generates `<`, `<=`, `>`, `>=`; `bool operator==(const T&) const = default;` generates `==` and `!=`. Memberwise in declaration order.

## Examples

### Example 1: A complex-number class with arithmetic operators  ([`example_1.cpp`](example_1.cpp))

```cpp
#include <cmath>
#include <iostream>

class Complex {
public:
    Complex(double re = 0, double im = 0) : re_(re), im_(im) {}
    double re() const { return re_; }
    double im() const { return im_; }
    double abs() const { return std::hypot(re_, im_); }
    double argDeg() const { return std::atan2(im_, re_) * 180 / 3.14159265358979; }

    Complex& operator+=(const Complex& o) { re_ += o.re_; im_ += o.im_; return *this; }
    Complex& operator-=(const Complex& o) { re_ -= o.re_; im_ -= o.im_; return *this; }
    Complex& operator*=(const Complex& o) { double r = re_ * o.re_ - im_ * o.im_; im_ = re_ * o.im_ + im_ * o.re_; re_ = r; return *this; }
    Complex& operator/=(const Complex& o) {
        double d = o.re_ * o.re_ + o.im_ * o.im_;
        double r = (re_ * o.re_ + im_ * o.im_) / d;
        im_ = (im_ * o.re_ - re_ * o.im_) / d;
        re_ = r;
        return *this;
    }
    Complex operator-() const { return {-re_, -im_}; }       // unary minus
    bool operator==(const Complex&) const = default;
private:
    double re_, im_;
};

Complex operator+(Complex a, const Complex& b) { return a += b; }   // free functions built on the compound ones
Complex operator-(Complex a, const Complex& b) { return a -= b; }
Complex operator*(Complex a, const Complex& b) { return a *= b; }
Complex operator/(Complex a, const Complex& b) { return a /= b; }

int main() {
    Complex v(230, 0), z(8, 6);                       // phasor voltage and impedance
    Complex i = v / z;                                // current
    Complex s = v * Complex(i.re(), -i.im());         // S = V I*
    std::cout << "I = " << i.re() << " + j" << i.im() << " A, |I| = " << i.abs() << " A at " << i.argDeg() << " deg\n";
    std::cout << "S = " << s.re() << " W + j" << s.im() << " VAR\n";
    Complex sum = 2.0 + z;                            // works because + is a free function and 2.0 converts
    std::cout << "2 + z = " << sum.re() << " + j" << sum.im() << ", -z = " << (-z).re() << ", z == z: " << (z == Complex(8, 6)) << '\n';
}
```

### Example 2: Defaulted comparisons with <=> and sorting user types  ([`example_2.cpp`](example_2.cpp))

```cpp
#include <algorithm>
#include <compare>
#include <iostream>
#include <string>
#include <vector>

struct Version {
    int major, minor, patch;
    auto operator<=>(const Version&) const = default;    // compares major, then minor, then patch
    bool operator==(const Version&) const = default;
};

struct Student {
    std::string name;
    double cgpa;
    std::strong_ordering operator<=>(const Student& o) const {   // custom: higher CGPA first, then name
        if (cgpa != o.cgpa) return cgpa > o.cgpa ? std::strong_ordering::less : std::strong_ordering::greater;
        return name <=> o.name;
    }
    bool operator==(const Student& o) const { return name == o.name && cgpa == o.cgpa; }
};

int main() {
    std::vector<Version> vs{{1, 10, 0}, {1, 2, 9}, {2, 0, 0}, {1, 2, 10}};
    std::sort(vs.begin(), vs.end());
    for (const auto& v : vs) std::cout << v.major << '.' << v.minor << '.' << v.patch << "  ";
    std::cout << "\nlatest is 2.0.0? " << std::boolalpha << (*std::max_element(vs.begin(), vs.end()) == Version{2, 0, 0}) << '\n';
    std::vector<Student> st{{"Pooja", 8.9}, {"Qasim", 9.2}, {"Riya", 9.4}, {"Ujjwal", 8.9}};
    std::sort(st.begin(), st.end());
    for (const auto& s : st) std::cout << s.name << '(' << s.cgpa << ") ";
    std::cout << '\n';
}
```

### Example 3: A Money class with integer paise and safe arithmetic  ([`example_3.cpp`](example_3.cpp))

```cpp
#include <compare>
#include <cstdlib>
#include <format>
#include <iostream>
#include <string>

class Money {
public:
    static Money rupees(long long r, int paise = 0) { return Money(r * 100 + paise); }
    Money& operator+=(Money o) { paise_ += o.paise_; return *this; }
    Money& operator-=(Money o) { paise_ -= o.paise_; return *this; }
    Money operator*(double factor) const { return Money(static_cast<long long>(paise_ * factor + (paise_ >= 0 ? 0.5 : -0.5))); }
    auto operator<=>(const Money&) const = default;
    std::string str() const { return std::format("Rs {}{}.{:02}", paise_ < 0 ? "-" : "", std::llabs(paise_) / 100, std::llabs(paise_) % 100); }
private:
    explicit Money(long long paise) : paise_(paise) {}
    long long paise_;
};

Money operator+(Money a, Money b) { return a += b; }
Money operator-(Money a, Money b) { return a -= b; }

int main() {
    Money price = Money::rupees(1499, 50), gst = price * 0.18, total = price + gst;
    std::cout << price.str() << " + GST " << gst.str() << " = " << total.str() << '\n';
    Money budget = Money::rupees(1700);
    std::cout << "within budget? " << std::boolalpha << (total <= budget) << ", left " << (budget - total).str() << '\n';
}
```

## Practice

1. Write a `Fraction` class with `+ - * /`, always reduced, and `<=>`.
2. Add `operator*(double, Vector2)` as a free function.
3. Sort a vector of `Date` structs using a defaulted `<=>`.
4. Why is `+` usually a free function and `+=` a member?

---

[⬅ Day 051](../Day-051-static-Members-Friends-and-Singletons/README.md) · [🏠 Home](../README.md) · [Day 053 ➡](../Day-053-Operator-Overloading-II-Streams-Subscript-Call-Increment-and-Conversions/README.md)
