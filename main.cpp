// Input:  matrix A, then an operator, then a second operand if needed.
//   + - * /   second operand is a matrix
//   ^         second operand is a positive integer
//   T D I     no second operand
// Output: the result only, or ERROR.
#include <iostream>
#include <string>
#include <cmath>
#include "Complex.h"
#include "Matrix.h"
#include "basic_ops.h"
#include "mul_pow.h"
#include "Determinant.h"
#include "inverse_div.h"
using namespace std;

// Removes spaces (and Windows '\r') from both ends
string trim(string s) {
    size_t first = s.find_first_not_of(" \t\r");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r");
    return s.substr(first, last - first + 1);
}

// Converts text to a positive integer, digits only
bool parsePower(string s, int& x) {
    if (s.empty() || s.length() > 9) return false;
    x = 0;
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        x = x * 10 + (s[i] - '0');
    }
    return x >= 1;
}

// False if any value became too large to store (inf or nan)
bool isFinite(Complex z) {
    return isfinite(z.getReal()) && isfinite(z.getImag());
}

bool isFinite(Matrix& M) {
    for (int i = 0; i < M.getRows(); i++) {
        for (int j = 0; j < M.getCols(); j++) {
            if (!isFinite(M.get(i, j))) return false;
        }
    }
    return true;
}

// Reads the input, runs the operation and prints the result.
// Returns false on any error.
bool run() {
    // static: each matrix is large, so keep them off the stack
    static Matrix A, B, result;
    string line, op;

    if (!getline(cin, line) || !Matrix::parseMatrix(trim(line), A)) return false;
    if (!getline(cin, op)) return false;
    op = trim(op);
    if (!isValidOperator(op)) return false;

    // Operators with one operand
    if (op == "D") {
        Complex det;
        if (!determinant(A, det) || !isFinite(det)) return false;
        cout << det.toString() << endl;
        return true;
    }
    if (op == "T") {
        transpose(A, result);
        result.printMatrix();
        return true;
    }
    if (op == "I") {
        if (!A.inverse(result)) return false;
        result.printMatrix();
        return true;
    }

    // Operators with two operands
    if (!getline(cin, line)) return false;
    line = trim(line);
    bool ok = false;

    if (op == "^") {
        int x;
        ok = parsePower(line, x) && power(A, x, result);
    }
    else {
        if (!Matrix::parseMatrix(line, B)) return false;
        if (op == "+") ok = add(A, B, result);
        else if (op == "-") ok = subtract(A, B, result);
        else if (op == "*") ok = multiply(A, B, result);
        else if (op == "/") ok = divide(A, B, result);
    }

    if (!ok || !isFinite(result)) return false;
    result.printMatrix();
    return true;
}

int main() {
    if (!run()) {
        cout << "ERROR" << endl;
    }
    return 0;
}
