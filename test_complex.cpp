#include <iostream>
#include <string>
#include "Complex.h"
using namespace std;

int passed = 0;
int total = 0;

void check(string name, bool condition) {
    total++;
    if (condition) {
        passed++;
        cout << name << ": PASS" << endl;
    } else {
        cout << name << ": FAIL" << endl;
    }
}

// True if the text is read correctly and prints as expected
bool readsAs(string text, string expected) {
    Complex z;
    return Complex::parse(text, z) && z.toString() == expected;
}

// True if the text is refused
bool refuses(string text) {
    Complex z;
    return !Complex::parse(text, z);
}

int main() {
    Complex a(1, 2), b(3, -4), result;

    // --- Arithmetic ---
    check("Add", a.add(b).equals(Complex(4, -2)));
    check("Subtract", a.subtract(b).equals(Complex(-2, 6)));
    check("Multiply", a.multiply(b).equals(Complex(11, 2)));
    check("Divide", a.divide(b, result) && result.equals(Complex(-0.2, 0.4)));
    check("Reject divide by zero", !a.divide(Complex(0, 0), result));

    // A very small divisor is not zero, so the division must work
    check("Divide by a very small number",
        Complex(1, 0).divide(Complex(0.0000001, 0), result)
        && result.equals(Complex(10000000, 0)));

    // --- Absolute value and comparisons ---
    check("Absolute value", Complex(3, 4).abs() == 5);
    check("isZero", Complex(0, 0).isZero() && !a.isZero());
    check("equals", a.equals(Complex(1, 2)) && !a.equals(b));

    // --- Reading text ---
    check("Read real numbers", readsAs("5.2", "5.2") && readsAs("-2.5", "-2.5"));
    check("Read two parts", readsAs("3+4i", "3+4i") && readsAs("-3-i", "-3-i"));
    check("Read only an imaginary part", readsAs("4i", "4i") && readsAs("-0.5i", "-0.5i"));
    check("Read i, +i and -i", readsAs("i", "i") && readsAs("+i", "i") && readsAs("-i", "-i"));
    check("Read an exponent", readsAs("1e-3+2i", "0.001+2i"));

    // --- Printing ---
    check("Print without extra zeros", Complex(1.5, 0).toString() == "1.5" && Complex(7, 0).toString() == "7");
    check("Round to 4 decimals", Complex(1.23456, 0).toString() == "1.2346");
    check("Hide a part that is zero", Complex(0, 2).toString() == "2i" && Complex(0, 0).toString() == "0");
    check("Never print -0", Complex(-0.00001, 0).toString() == "0");
    check("Very small imaginary part", Complex(1, -0.00001).toString() == "1");

    // --- Text that must be refused ---
    check("Reject empty text", refuses(""));
    check("Reject words", refuses("abc") && refuses("nan"));
    check("Reject two decimal points", refuses("1.2.3"));
    check("Reject i in the wrong place", refuses("2i+3") && refuses("3+4ii"));
    check("Reject a sign alone", refuses("+") && refuses("-"));

    cout << "\nResult: " << passed << " / " << total << " passed." << endl;
    return 0;
}
