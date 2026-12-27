// test_determinant.cpp - written by Member 5
// Tests determinant() against real, complex, singular, pivot-swap, 1x1,
// non-square, and 100x100 matrices.
#include <iostream>
#include <string>
#include "Matrix.h"
#include "Complex.h"
#include "Determinant.h"
using namespace std;

void checkDet(string name, Matrix A, bool expectOk, Complex expected) {
    Complex actual;
    bool ok = determinant(A, actual);

    cout << "[" << name << "] ";
    if (!expectOk) {
        if (!ok) {
            cout << "PASS (Expected: ERROR, Got: ERROR)" << endl;
        } else {
            cout << "FAIL (Expected: ERROR, Got: " << actual.toString() << ")" << endl;
        }
        return;
    }

    if (ok && actual.equals(expected)) {
        cout << "PASS (Expected: " << expected.toString()
             << ", Got: " << actual.toString() << ")" << endl;
    } else if (!ok) {
        cout << "FAIL (Expected: " << expected.toString()
             << ", Got: ERROR)" << endl;
    } else {
        cout << "FAIL (Expected: " << expected.toString()
             << ", Got: " << actual.toString() << ")" << endl;
    }
}

int main() {
    // 1. Example 4 from project PDF: [1 -2.5; 4 5.2] -> 15.2
    static Matrix m1(2, 2);
    m1.set(0, 0, Complex(1, 0));    m1.set(0, 1, Complex(-2.5, 0));
    m1.set(1, 0, Complex(4, 0));    m1.set(1, 1, Complex(5.2, 0));
    checkDet("Example 4 (2x2 real)", m1, true, Complex(15.2, 0));

    // 2. Example 7 from project PDF: non-square 2x3 -> ERROR
    static Matrix m2(2, 3);
    m2.set(0, 0, Complex(1, 0)); m2.set(0, 1, Complex(-2.5, 0)); m2.set(0, 2, Complex(10, 0));
    m2.set(1, 0, Complex(4, 0)); m2.set(1, 1, Complex(5.2, 0));  m2.set(1, 2, Complex(12, 0));
    checkDet("Example 7 (2x3 ERROR)", m2, false, Complex(0, 0));

    // 3. 1x1 real matrix: [7.5] -> 7.5
    static Matrix m3(1, 1);
    m3.set(0, 0, Complex(7.5, 0));
    checkDet("1x1 real", m3, true, Complex(7.5, 0));

    // 4. 1x1 complex matrix: [2-3i] -> 2-3i
    static Matrix m4(1, 1);
    m4.set(0, 0, Complex(2, -3));
    checkDet("1x1 complex", m4, true, Complex(2, -3));

    // 5. Zero diagonal pivot (row swap flips sign): [0 1; 1 0] -> -1
    static Matrix m5(2, 2);
    m5.set(0, 0, Complex(0, 0)); m5.set(0, 1, Complex(1, 0));
    m5.set(1, 0, Complex(1, 0)); m5.set(1, 1, Complex(0, 0));
    checkDet("Zero pivot swap", m5, true, Complex(-1, 0));

    // 6. 3x3 real matrix: [6 1 1; 4 -2 5; 2 8 7] -> -306
    static Matrix m6(3, 3);
    m6.set(0, 0, Complex(6, 0)); m6.set(0, 1, Complex(1, 0));  m6.set(0, 2, Complex(1, 0));
    m6.set(1, 0, Complex(4, 0)); m6.set(1, 1, Complex(-2, 0)); m6.set(1, 2, Complex(5, 0));
    m6.set(2, 0, Complex(2, 0)); m6.set(2, 1, Complex(8, 0));  m6.set(2, 2, Complex(7, 0));
    checkDet("3x3 real", m6, true, Complex(-306, 0));

    // 7. Singular matrix (proportional rows): [1 2; 2 4] -> 0
    static Matrix m7(2, 2);
    m7.set(0, 0, Complex(1, 0)); m7.set(0, 1, Complex(2, 0));
    m7.set(1, 0, Complex(2, 0)); m7.set(1, 1, Complex(4, 0));
    checkDet("Singular matrix", m7, true, Complex(0, 0));

    // 8. 2x2 complex matrix with imaginary pivot: [5i 2; 1 3-i]
    // det = (5i)(3-i) - (2)(1) = (15i - 5i^2) - 2 = (5 + 15i) - 2 = 3 + 15i
    static Matrix m8(2, 2);
    m8.set(0, 0, Complex(0, 5)); m8.set(0, 1, Complex(2, 0));
    m8.set(1, 0, Complex(1, 0)); m8.set(1, 1, Complex(3, -1));
    checkDet("2x2 complex pivot", m8, true, Complex(3, 15));

    // 9. 100x100 identity matrix -> 1 (proves speed & size requirement)
    static Matrix m9(100, 100);
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            m9.set(i, j, Complex(i == j ? 1.0f : 0.0f, 0.0f));
        }
    }
    checkDet("100x100 identity", m9, true, Complex(1, 0));

    return 0;
}
