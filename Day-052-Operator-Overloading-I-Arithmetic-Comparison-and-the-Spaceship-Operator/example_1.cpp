// Day 052 · Operator Overloading I: Arithmetic, Comparison and the Spaceship Operator
// A complex-number class with arithmetic operators
// Compile: g++ -std=c++20 -Wall -Wextra example_1.cpp -o example_1
// Run:     ./example_1      (Windows: example_1.exe)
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
