#include <iostream>
#include <string>
#include "Matrix.h"
#include "inverse_div.h"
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
    static Matrix a, invA, result; // static: too large for the stack

    // --- 1. Valid Inverse Tests ---

    // 2x2 real matrix: [1 2; 3 4] -> inverse is [-2 1; 1.5 -0.5]
    Matrix::parseMatrix("[1 2; 3 4]", a);
    check("Inverse 2x2 real matrix",
        a.inverse(invA)
        && invA.getRows() == 2 && invA.getCols() == 2
        && invA.get(0, 0).equals(Complex(-2, 0))
        && invA.get(0, 1).equals(Complex(1, 0))
        && invA.get(1, 0).equals(Complex(1.5f, 0))
        && invA.get(1, 1).equals(Complex(-0.5f, 0)));

    // 1x1 matrix: [4] -> inverse is [0.25]
    Matrix::parseMatrix("[4]", a);
    check("Inverse 1x1 matrix",
        a.inverse(invA)
        && invA.getRows() == 1 && invA.getCols() == 1
        && invA.get(0, 0).equals(Complex(0.25f, 0)));

    // Identity matrix: [1 0; 0 1] -> inverse is [1 0; 0 1]
    Matrix::parseMatrix("[1 0; 0 1]", a);
    check("Inverse Identity 2x2",
        a.inverse(invA)
        && invA.get(0, 0).equals(Complex(1, 0))
        && invA.get(0, 1).equals(Complex(0, 0))
        && invA.get(1, 0).equals(Complex(0, 0))
        && invA.get(1, 1).equals(Complex(1, 0)));

    // Needs pivoting (0 on diagonal): [0 1; 2 0] -> inverse is [0 0.5; 1 0]
    Matrix::parseMatrix("[0 1; 2 0]", a);
    check("Inverse 2x2 with pivoting",
        a.inverse(invA)
        && invA.get(0, 0).equals(Complex(0, 0))
        && invA.get(0, 1).equals(Complex(0.5f, 0))
        && invA.get(1, 0).equals(Complex(1, 0))
        && invA.get(1, 1).equals(Complex(0, 0)));

    // 2x2 Complex matrix: [i 0; 0 2] -> inverse is [-i 0; 0 0.5]
    Matrix::parseMatrix("[i 0; 0 2]", a);
    check("Inverse 2x2 complex diagonal",
        a.inverse(invA)
        && invA.get(0, 0).equals(Complex(0, -1))
        && invA.get(0, 1).equals(Complex(0, 0))
        && invA.get(1, 0).equals(Complex(0, 0))
        && invA.get(1, 1).equals(Complex(0.5f, 0)));

    // --- 2. Invalid / Reject Cases ---

    // Singular matrix (det = 0): [1 2; 2 4]
    Matrix::parseMatrix("[1 2; 2 4]", a);
    check("Reject singular 2x2 matrix", !a.inverse(invA));

    // Zero matrix: [0 0; 0 0]
    Matrix::parseMatrix("[0 0; 0 0]", a);
    check("Reject zero 2x2 matrix", !a.inverse(invA));

    // Non-square matrix: [1 2 3; 4 5 6]
    Matrix::parseMatrix("[1 2 3; 4 5 6]", a);
    check("Reject non-square 2x3 matrix", !a.inverse(invA));

    // Empty matrix
    static Matrix empty;
    check("Reject empty matrix", !empty.inverse(invA));

    // Singular with large values: pivot is tiny only compared to its row
    Matrix::parseMatrix("[10 20 30;40 50 60;70 80 90]", a);
    check("Reject singular 3x3 with large values", !a.inverse(invA));

    // --- Division Tests: A / B = A * inverse(B) ---
    static Matrix b;

    Matrix::parseMatrix("[19 22;43 50]", a);
    Matrix::parseMatrix("[5 6;7 8]", b);
    check("Divide 2x2 real", divide(a, b, result) && result.toString() == "[1 2;3 4]");

    Matrix::parseMatrix("[2 4]", a);
    Matrix::parseMatrix("[2 0;0 4]", b);
    check("Divide 1x2 by 2x2", divide(a, b, result) && result.toString() == "[1 1]");

    Matrix::parseMatrix("[1+i]", a);
    Matrix::parseMatrix("[i]", b);
    check("Divide complex", divide(a, b, result) && result.toString() == "[1-i]");

    Matrix::parseMatrix("[1 2;3 4]", a);
    Matrix::parseMatrix("[1 2;2 4]", b);
    check("Reject divide by singular matrix", !divide(a, b, result));

    Matrix::parseMatrix("[1 2 3]", a);
    Matrix::parseMatrix("[1 2;3 4]", b);
    check("Reject divide with wrong sizes", !divide(a, b, result));

    Matrix::parseMatrix("[1 2 3;4 5 6]", b);
    check("Reject divide by non-square matrix", !divide(a, b, result));

    // --- 3. Visual Output Check ---
    cout << "\nResult: " << passed << " / " << total << " passed." << endl;

    Matrix::parseMatrix("[1 2; 3 4]", a);
    if (a.inverse(invA)) {
        cout << "Visual check inverse([1 2; 3 4]): ";
        invA.printMatrix();
    }

    return 0;
}
