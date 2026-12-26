#include "Determinant.h"
#include <cmath>

bool determinant(Matrix A, Complex& result) {
    int m = A.getRows();
    int n = A.getCols();
    Complex a[MAX_SIZE][MAX_SIZE];

    if (m <= 0 || m != n) {
        return false;
    }
    else if (m == 1) {
        result = A.get(0, 0);
        return true;
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            a[i][j] = A.get(i, j);
        }
    }
    int sign = 1;
    Complex det(1.0f, 0.0f);
    for (int col = 0; col < n; col++) {
        int pivotRow = col;
        float maxMag = a[col][col].abs();

        for (int row = col + 1; row < n; row++) {
            float mag = a[row][col].abs();
            if (mag > maxMag) {
                maxMag = mag;
                pivotRow = row;
            }
        }
        if (maxMag < EPS) {
            result = Complex(0.0f, 0.0f);
            return true;
        }
        if (pivotRow != col) {
            for (int k = col; k < n; k++) {
                Complex temp = a[col][k];
                a[col][k] = a[pivotRow][k];
                a[pivotRow][k] = temp;
            }
            sign = -sign;
        }
        for (int row = col + 1; row < n; row++) {
            Complex factor;
            a[row][col].divide(a[col][col], factor);
            a[row][col] = Complex(0.0f, 0.0f);

            for (int k = col + 1; k < n; k++) {
                a[row][k] = a[row][k].subtract(factor.multiply(a[col][k]));
            }
        }
        det = det.multiply(a[col][col]);
    }
    float re = (sign == -1) ? -det.getReal() : det.getReal();
    float im = (sign == -1) ? -det.getImag() : det.getImag();
    if (fabs(re) < EPS)
     re = 0.0f;
    if (fabs(im) < EPS)
        im = 0.0f;
    result = Complex(re, im);
    return true;
}
