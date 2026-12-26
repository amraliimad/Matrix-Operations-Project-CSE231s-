#include "Matrix.h"
bool Matrix::inverse(Matrix& result) {
    // 1. التأكد إنها square
    if (rows != cols || rows <= 0) {
        return false;
    }

    int n = rows;

    // 2. نسخ المصفوفة الحالية وعمل identity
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

    // الـ loop الرئيسي على الأعمدة
    for (int i = 0; i < n; i++) {

        // 3. اختيار الـ pivot (أكبر رقم في العمود)
        int pivotRow = i;
        float maxVal = a.data[i][i].abs();

        for (int r = i + 1; r < n; r++) {
            float val = a.data[r][i].abs();
            if (val > maxVal) {
                maxVal = val;
                pivotRow = r;
            }
        }

        // 4. فحص الـ singular
        if (maxVal < EPS) {
            return false;
        }

        // 5. تبديل الصفين في a و inv
        if (pivotRow != i) {
            for (int c = 0; c < n; c++) {
                Complex tempA = a.data[i][c];
                a.data[i][c] = a.data[pivotRow][c];
                a.data[pivotRow][c] = tempA;

                Complex tempInv = inv.data[i][c];
                inv.data[i][c] = inv.data[pivotRow][c];
                inv.data[pivotRow][c] = tempInv;
            }
        }

        // 6. قسمة صف الـ pivot عشان الـ pivot يبقى 1
        Complex pivot = a.data[i][i];
        for (int c = 0; c < n; c++) {
            Complex resA, resInv;
            if (!a.data[i][c].divide(pivot, resA)) return false;
            if (!inv.data[i][c].divide(pivot, resInv)) return false;

            a.data[i][c] = resA;
            inv.data[i][c] = resInv;
        }

        // 7. تصفير باقي العمود في كل الصفوف التانية
        for (int r = 0; r < n; r++) {
            if (r == i) continue;

            Complex factor = a.data[r][i];
            for (int c = 0; c < n; c++) {
                a.data[r][c] = a.data[r][c].subtract(factor.multiply(a.data[i][c]));
                inv.data[r][c] = inv.data[r][c].subtract(factor.multiply(inv.data[i][c]));
            }
        }
    }

    // 8. تخزين النتيجة
    result = inv;
    return true;
}