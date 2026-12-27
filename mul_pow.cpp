#include "mul-pow.h"
#include "matrix_ops.h"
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
            Complex sum(0.0f, 0.0f);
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

    Matrix res = A;
    for (int i = 1; i < x; i++) {
        multiply(res, A, res);
    }

    result = res;
    return true;
}
