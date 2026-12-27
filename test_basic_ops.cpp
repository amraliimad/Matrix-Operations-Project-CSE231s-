#include <iostream>
#include <string>
#include "Matrix.h"
#include "basic_ops.h"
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
    static Matrix a, b, result, empty; // static: too large for the stack

    // --- Add and subtract ---
    Matrix::parseMatrix("[1 2;3 4]", a);
    Matrix::parseMatrix("[5 6;7 8]", b);
    check("Add 2x2", add(a, b, result) && result.toString() == "[6 8;10 12]");
    check("Subtract 2x2", subtract(a, b, result) && result.toString() == "[-4 -4;-4 -4]");

    // Complex and decimal numbers
    Matrix::parseMatrix("[1+i -2.5]", a);
    Matrix::parseMatrix("[1-i 2.5]", b);
    check("Add complex and decimal", add(a, b, result) && result.toString() == "[2 0]");
    check("Subtract complex and decimal", subtract(a, b, result) && result.toString() == "[2i -5]");

    // Different sizes must be refused
    Matrix::parseMatrix("[1 2 3]", b);
    check("Reject add with different sizes", !add(a, b, result));
    check("Reject subtract with different sizes", !subtract(a, b, result));

    // --- Transpose ---
    Matrix::parseMatrix("[1 2 3;4 5 6]", a);
    transpose(a, result);
    check("Transpose 2x3", result.toString() == "[1 4;2 5;3 6]");

    // The answer goes into the same matrix
    transpose(a, a);
    check("Transpose into the same matrix", a.toString() == "[1 4;2 5;3 6]");

    // Two transposes give the original matrix
    transpose(result, result);
    check("Transpose twice", result.toString() == "[1 2 3;4 5 6]");

    // --- Checks ---
    Matrix::parseMatrix("[1 2;3 4]", a);
    Matrix::parseMatrix("[1 2 3;4 5 6]", b);
    check("sameSize", sameSize(a, a) && !sameSize(a, b));
    check("isSquare", isSquare(a) && !isSquare(b));
    check("canMultiply", canMultiply(a, b) && !canMultiply(b, a));
    check("Reject an empty matrix", !sameSize(empty, empty) && !isSquare(empty) && !canMultiply(empty, empty));

    // --- Operators ---
    string ops = "+-*/^TDI";
    bool allValid = true;
    for (size_t i = 0; i < ops.length(); i++) {
        if (!isValidOperator(ops.substr(i, 1))) allValid = false;
    }
    check("Accept the 8 operators", allValid);
    check("Reject other operators", !isValidOperator("%") && !isValidOperator("t") && !isValidOperator("++") && !isValidOperator(""));

    cout << "\nResult: " << passed << " / " << total << " passed." << endl;
    return 0;
}
