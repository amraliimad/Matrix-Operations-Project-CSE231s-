#include "mul_pow.h"
#include "basic_ops.h"
#include "Complex.h"
#include "Matrix.h"

bool multiply (Matrix& A, Matrix& B, Matrix& result) {
    if (!canMultiply(A, B) ||
        A.getRows() > MAX_SIZE || A.getCols() > MAX_SIZE ||
        B.getRows() > MAX_SIZE || B.getCols() > MAX_SIZE) {
        return false; 
    }

    Matrix temp(A.getRows(), B.getCols());

    for (int i = 0; i < A.getRows(); i++) {
        for (int j = 0; j < B.getCols(); j++) {
            Complex sum(0, 0);
            for (int k = 0; k < A.getCols(); k++) {
                sum = sum.add(A.get(i, k).multiply(B.get(k, j)));
            }
            temp.set(i, j, sum);
        }
    }

    result = temp;
    return true;
}

bool power(Matrix& A, int x, Matrix& result) {
    if (!isSquare(A) ||
        A.getRows() > MAX_SIZE || A.getCols() > MAX_SIZE ||
        x < 1) {
        return false; 
    }

    // Repeated squaring: A^13 = A * A^4 * A^8, so large powers need few multiplications
    Matrix res = A;
    Matrix base = A;
    int left = x - 1;                    // res already holds A^1
    while (left > 0) {
        if (left % 2 == 1) {
            multiply(res, base, res);
        }
        multiply(base, base, base);      // A, A^2, A^4, A^8, ...
        left = left / 2;
    }

    result = res;
    return true;
}
