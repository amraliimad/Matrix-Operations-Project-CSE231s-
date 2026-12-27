#ifndef MUL_POW_H
#define MUL_POW_H

#include "Matrix.h"
#include "Complex.h"
#include "matrix_ops.h"

bool multiply(Matrix& A, Matrix& B, Matrix& result);
bool power(Matrix& A, int x, Matrix& result);

#endif
