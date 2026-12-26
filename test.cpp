#include <iostream>
#include "Matrix.h"
using namespace std;

int main() {
    Matrix m;

    if (Matrix::parseMatrix("[1 3+4i; 5 -2i]", m)) {
        cout << "Rows: " << m.getRows() << ", Cols: " << m.getCols() << endl;
        cout << "toString: " << m.toString() << endl;
        cout << "printMatrix: ";
        m.printMatrix();
    } else {
        cout << "Invalid matrix!" << endl;
    }

    if (!Matrix::parseMatrix("[1 2; 3]", m)) {
        cout << "Test 2 Passed (rejected mismatched cols)" << endl;
    }

    if (!Matrix::parseMatrix("1 2; 3 4", m)) {
        cout << "Test 3 Passed (rejected missing brackets)" << endl;
    }
    return 0;
}
