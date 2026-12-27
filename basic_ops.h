#ifndef MATRIX_OPS_H
#define MATRIX_OPS_H

#include <string>
#include "Matrix.h"
using namespace std;

bool isValidOperator(const string& op);
bool add(Matrix& A, Matrix& B, Matrix& out);
bool subtract(Matrix& A, Matrix& B, Matrix& out);
void transpose(Matrix& A, Matrix& out);
bool sameSize(Matrix& A, Matrix& B);
bool isSquare(Matrix& A);
bool canMultiply(Matrix& A, Matrix& B);

#endif