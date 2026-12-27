#include <iostream>
#include <string>
#include "Matrix.h"
#include "mul_pow.h"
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

int main() {
    static Matrix a, b, result, other; // static: too large for the stack

    // --- Multiply ---
    Matrix::parseMatrix("[1 2;3 4]", a);
    Matrix::parseMatrix("[5 6;7 8]", b);
    check("Multiply 2x2", multiply(a, b, result) && result.toString() == "[19 22;43 50]");

    // Changing the order changes the answer
    check("Order matters", multiply(b, a, other) && other.toString() == "[23 34;31 46]");

    // Multiplying by the identity matrix changes nothing
    Matrix::parseMatrix("[1 0;0 1]", b);
    check("Multiply by identity", multiply(a, b, result) && result.toString() == a.toString());

    // Different sizes that match: 2x3 by 3x1 gives 2x1
    Matrix::parseMatrix("[1 2 3;4 5 6]", a);
    Matrix::parseMatrix("[1;2;3]", b);
    check("Multiply 2x3 by 3x1", multiply(a, b, result) && result.toString() == "[14;32]");
    check("Reject sizes that do not match", !multiply(b, a, result));

    // Complex numbers
    Matrix::parseMatrix("[1+2i i]", a);
    Matrix::parseMatrix("[3-4i;i]", b);
    check("Multiply complex", multiply(a, b, result) && result.toString() == "[10+2i]");

    // --- Power ---
    Matrix::parseMatrix("[1 2;3 4]", a);
    check("Power 1", power(a, 1, result) && result.toString() == "[1 2;3 4]");
    check("Power 3", power(a, 3, result) && result.toString() == "[37 54;81 118]");

    // Power 13 must equal 12 ordinary multiplications
    Matrix::parseMatrix("[1 1;1 0]", a);
    other = a;
    for (int i = 1; i < 13; i++) {
        multiply(other, a, other);
    }
    check("Power 13 equals repeated multiplication", power(a, 13, result) && result.toString() == other.toString());

    // A large power must finish quickly
    Matrix::parseMatrix("[1 1;0 1]", a);
    check("Power 1000000", power(a, 1000000, result) && result.toString() == "[1 1000000;0 1]");

    // i to the power 2 is -1
    Matrix::parseMatrix("[i]", a);
    check("Power of i", power(a, 2, result) && result.toString() == "[-1]");

    // --- Powers that must be refused ---
    check("Reject power 0 and negative powers", !power(a, 0, result) && !power(a, -2, result));
    Matrix::parseMatrix("[1 2 3;4 5 6]", a);
    check("Reject power of a non-square matrix", !power(a, 2, result));

    cout << "\nResult: " << passed << " / " << total << " passed." << endl;
    return 0;
}
