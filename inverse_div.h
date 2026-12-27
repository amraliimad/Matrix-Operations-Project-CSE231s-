#ifndef INVERSE_DIV_H
#define INVERSE_DIV_H

#include "Matrix.h"

// Matrix::inverse() is declared in Matrix.h and written in inverse_div.cpp

// result = A * inverse(B)
bool divide(Matrix& A, Matrix& B, Matrix& result);

#endif
