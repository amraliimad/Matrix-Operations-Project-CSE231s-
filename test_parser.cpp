#include <iostream>
#include <string>
#include "Matrix.h"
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
    Matrix m;

    // --- Valid matrix parsing ---
    check("Parse 2x2 real matrix",
        Matrix::parseMatrix("[1 -2.5;4 5.2]", m)
        && m.getRows() == 2 && m.getCols() == 2
        && m.get(0, 0).equals(Complex(1, 0))
        && m.get(0, 1).equals(Complex(-2.5f, 0))
        && m.get(1, 0).equals(Complex(4, 0))
        && m.get(1, 1).equals(Complex(5.2f, 0)));

    check("Parse 3x3 PDF Ex 1 matrix",
        Matrix::parseMatrix("[1 -2.5 3;4 5.25 6;7 8 9.12]", m)
        && m.getRows() == 3 && m.getCols() == 3
        && m.get(2, 2).equals(Complex(9.12f, 0)));

    check("Parse 1x1 matrix",
        Matrix::parseMatrix("[42]", m)
        && m.getRows() == 1 && m.getCols() == 1
        && m.get(0, 0).equals(Complex(42, 0)));

    check("Parse 2x2 complex matrix",
        Matrix::parseMatrix("[1+2i -i;3-4i 0]", m)
        && m.getRows() == 2 && m.getCols() == 2
        && m.get(0, 0).equals(Complex(1, 2))
        && m.get(0, 1).equals(Complex(0, -1))
        && m.get(1, 0).equals(Complex(3, -4))
        && m.get(1, 1).equals(Complex(0, 0)));

    check("Parse with outer whitespace",
        Matrix::parseMatrix("  [1 2;3 4]  ", m)
        && m.getRows() == 2 && m.getCols() == 2);

    // --- toString() formatting ---
    Matrix::parseMatrix("[1 -2.5 3;4 5.25 6;7 8 9.12]", m);
    check("toString 3x3 real",
        m.toString() == "[1 -2.5 3;4 5.25 6;7 8 9.12]");

    Matrix::parseMatrix("[3+i 4+0i;0-i 0+0i]", m);
    check("toString 2x2 complex cleanup",
        m.toString() == "[3+i 4;-i 0]");

    // --- Invalid inputs (must return false) ---
    check("Reject empty string", !Matrix::parseMatrix("", m));
    check("Reject missing brackets", !Matrix::parseMatrix("1 2;3 4", m));
    check("Reject missing closing bracket", !Matrix::parseMatrix("[1 2;3 4", m));
    check("Reject empty brackets '[]'", !Matrix::parseMatrix("[]", m));
    check("Reject jagged rows (PDF Ex 6)", !Matrix::parseMatrix("[1 -2.5 10;4 5.2]", m));
    check("Reject invalid number 'abc'", !Matrix::parseMatrix("[1 abc;3 4]", m));
    check("Reject invalid complex '2+3ii'", !Matrix::parseMatrix("[1 2+3ii;3 4]", m));
    check("Reject trailing semicolon", !Matrix::parseMatrix("[1 2;3 4;]", m));
    check("Reject leading semicolon", !Matrix::parseMatrix("[;1 2;3 4]", m));
    check("Reject double semicolon", !Matrix::parseMatrix("[1 2;;3 4]", m));
    check("Reject double space", !Matrix::parseMatrix("[1  2;3 4]", m));

    // Size > 100 check
    string tooWide = "[";
    for (int c = 0; c < 101; c++) {
        tooWide += (c == 0 ? "1" : " 1");
    }
    tooWide += "]";
    check("Reject 1x101 (exceeds MAX_SIZE)", !Matrix::parseMatrix(tooWide, m));

    cout << "\nResult: " << passed << " / " << total << " passed." << endl;
    cout << "Visual check of printMatrix(): ";
    Matrix::parseMatrix("[1 -2.5;4 5.2]", m);
    m.printMatrix();

    return 0;
}