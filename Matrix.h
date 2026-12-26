#ifndef MATRIX_H
#define MATRIX_H

#include <string>
#include "Complex.h"
using namespace std;

const int MAX_SIZE = 100;

class Matrix {
private:
    int rows;
    int cols;
    Complex data[MAX_SIZE][MAX_SIZE];

public:
    Matrix(int r = 0, int c = 0) { rows = r; cols = c; }

    int getRows() { return rows; }
    int getCols() { return cols; }
    void setSize(int r, int c) { rows = r; cols = c; }

    Complex get(int r, int c) { return data[r][c]; }
    void set(int r, int c, Complex val) { data[r][c] = val; }

    // Member 2 implements these three in Matrix.cpp:
    static bool parseMatrix(string input, Matrix& m);
    string toString();
    void printMatrix();
    bool inverse(Matrix& result);
};

#endif