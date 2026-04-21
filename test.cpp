#include "complex.hpp"
#include <iostream>
#include <cassert>
#include <sstream>

using namespace sjtu;

void test_constructors() {
    complex z;
    assert(z.real() == 0 && z.imag() == 0);

    complex z1 = 1;
    assert(z1.real() == 1 && z1.imag() == 0);

    complex z2 = 2.22;
    assert(z2.real() == 2.22 && z2.imag() == 0);

    complex z3(114.514);
    assert(z3.real() == 114.514 && z3.imag() == 0);

    complex z4(1, 2);
    assert(z4.real() == 1 && z4.imag() == 2);

    complex z5(2.22, 3.33);
    assert(z5.real() == 2.22 && z5.imag() == 3.33);

    complex x;
    complex y = x;
    assert(y.real() == 0 && y.imag() == 0);

    x = y = 2;
    assert(x.real() == 2 && x.imag() == 0);
    assert(y.real() == 2 && y.imag() == 0);

    std::cout << "Constructors passed!" << std::endl;
}

void test_accessors() {
    complex z(1, 2);
    assert(z.real() == 1);
    assert(z.imag() == 2);
    z.real() = 3;
    z.imag() = 4;
    assert(z.real() == 3 && z.imag() == 4);
    std::cout << "Accessors passed!" << std::endl;
}

void test_comparison() {
    complex a = 1, b = 2, c = 2;
    assert(!(a == b));
    assert(b == c);

    complex d(1.0000001, 1.0000001);
    complex e(1.0000002, 1.0000002);
    assert(d == e);

    std::cout << "Comparison passed!" << std::endl;
}

void test_arithmetic() {
    complex a(1, 2), b(3, 4);

    complex c = a + b;
    assert(c.real() == 4 && c.imag() == 6);

    complex d = a - b;
    assert(d.real() == -2 && d.imag() == -2);

    complex e = a * b; // (1+2i)(3+4i) = 3 + 4i + 6i - 8 = -5 + 10i
    assert(e.real() == -5 && e.imag() == 10);

    complex a_copy = a;
    a_copy *= b;
    assert(a_copy.real() == -5 && a_copy.imag() == 10);

    complex f = complex(1, 2) / complex(3, 4);
    // (1+2i)/(3+4i) = (1+2i)(3-4i)/25 = (3 - 4i + 6i + 8)/25 = (11 + 2i)/25 = 0.44 + 0.08i
    assert(sign(f.real() - 0.44) == 0 && sign(f.imag() - 0.08) == 0);

    complex f_copy = a;
    f_copy /= b;
    assert(sign(f_copy.real() - 0.44) == 0 && sign(f_copy.imag() - 0.08) == 0);

    complex g = -a;
    assert(g.real() == -1 && g.imag() == -2);

    complex h = ~a;
    assert(h.real() == 1 && h.imag() == -2);

    try {
        complex zero(0, 0);
        a / zero;
        assert(false);
    } catch (const divided_by_zero& e) {
        std::cout << "Division by zero caught: " << e.what() << std::endl;
    }

    std::cout << "Arithmetic passed!" << std::endl;
}

void test_output() {
    auto check = [](complex z, std::string expected) {
        std::stringstream ss;
        ss << z;
        if (ss.str() != expected) {
            std::cout << "Expected: " << expected << ", Got: " << ss.str() << std::endl;
            assert(false);
        }
    };

    check(complex(-2, 0), "-2.000000+0.000000i");
    check(complex(0, -2), "0.000000-2.000000i");
    check(complex(1, -1e-10), "1.000000+0.000000i");
    check(complex(-1e-10, 1), "0.000000+1.000000i");
    check(complex(1.2345678, -1.2345678), "1.234568-1.234568i");

    std::cout << "Output passed!" << std::endl;
}

void test_bool() {
    complex a;
    assert(!a);
    complex b(0.0000001);
    assert(!b);
    complex c(0.0000011); // Use something clearly > 1e-6
    assert(c);
    std::cout << "Bool conversion passed!" << std::endl;
}

int main() {
    test_constructors();
    test_accessors();
    test_comparison();
    test_arithmetic();
    test_output();
    test_bool();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}
