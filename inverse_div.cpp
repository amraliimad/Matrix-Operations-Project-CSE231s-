#include "inverse_div.h"
#include "mul_pow.h"

bool Matrix::inverse(Matrix& result) {
    // 1. The matrix must be square
    if (rows != cols || rows <= 0) {
        return false;
    }

    int n = rows;

    // 2. Copy this matrix and build an identity matrix
    Matrix a = *this;
    Matrix inv;
    inv.setSize(n, n);

    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (r == c) {
                inv.set(r, c, Complex(1, 0));
            } else {
                inv.set(r, c, Complex(0, 0));
            }
        }
    }

    // largest value in each original row, used to decide if a pivot is really zero
    double rowScale[MAX_SIZE];
    for (int r = 0; r < n; r++) {
        rowScale[r] = 0;
        for (int c = 0; c < n; c++) {
            if (a.data[r][c].abs() > rowScale[r]) rowScale[r] = a.data[r][c].abs();
        }
    }

    // Main loop over the columns
    for (int i = 0; i < n; i++) {

        // 3. Choose the pivot (largest value in the column)
        int pivotRow = i;
        double maxVal = a.data[i][i].abs();

        for (int r = i + 1; r < n; r++) {
            double val = a.data[r][i].abs();
            if (val > maxVal) {
                maxVal = val;
                pivotRow = r;
            }
        }

        // 4. Check if the matrix is singular
        if (maxVal <= PIVOT_EPS * rowScale[pivotRow]) {
            return false;
        }

        // 5. Swap the two rows in a and inv
        if (pivotRow != i) {
            double tempScale = rowScale[i];
            rowScale[i] = rowScale[pivotRow];
            rowScale[pivotRow] = tempScale;
            for (int c = 0; c < n; c++) {
                Complex tempA = a.data[i][c];
                a.data[i][c] = a.data[pivotRow][c];
                a.data[pivotRow][c] = tempA;

                Complex tempInv = inv.data[i][c];
                inv.data[i][c] = inv.data[pivotRow][c];
                inv.data[pivotRow][c] = tempInv;
            }
        }

        // 6. Divide the pivot row so the pivot becomes 1
        Complex pivot = a.data[i][i];
        for (int c = 0; c < n; c++) {
            Complex resA, resInv;
            if (!a.data[i][c].divide(pivot, resA)) return false;
            if (!inv.data[i][c].divide(pivot, resInv)) return false;

            a.data[i][c] = resA;
            inv.data[i][c] = resInv;
        }

        // 7. Make the rest of the column zero in all other rows
        for (int r = 0; r < n; r++) {
            if (r == i) continue;

            Complex factor = a.data[r][i];
            for (int c = 0; c < n; c++) {
                a.data[r][c] = a.data[r][c].subtract(factor.multiply(a.data[i][c]));
                inv.data[r][c] = inv.data[r][c].subtract(factor.multiply(inv.data[i][c]));
            }
        }
    }

    // 8. Store the result
    result = inv;
    return true;
}

// A / B = A * inverse(B)
bool divide(Matrix& A, Matrix& B, Matrix& result) {
    Matrix invB;
    if (!B.inverse(invB)) {
        return false; // B is not square or has no inverse
    }
    return multiply(A, invB, result); // false if sizes do not match
}
