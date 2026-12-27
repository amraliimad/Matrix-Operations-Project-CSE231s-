#include <iostream>
#include "Matrix.h"
#include "basic_ops.h"
using namespace std;

bool isValidOperator(const string& op) {
	if (op == "+" || op == "-" || op == "*" || op == "/" || op == "T" || op == "^" || op == "I" || op == "D") {
		return true;
	}
	return false;
}

bool add(Matrix& A, Matrix& B, Matrix& out) {

	if (A.getRows() != B.getRows() || A.getCols() != B.getCols()) {
		return false;
	}
	int r = A.getRows();
	int c = A.getCols();
	out.setSize(r, c);							// i for rows and j for coulumns
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c;j++) {
			Complex sum = A.get(i, j).add(B.get(i, j));
			out.set(i, j, sum);
		}
	}
	return true;
}

bool subtract(Matrix& A, Matrix& B, Matrix& out) {

	if (A.getRows() != B.getRows() || A.getCols() != B.getCols()) {
		return false;
	}

	int r = A.getRows();
	int c = A.getCols();
	out.setSize(r, c);							// i for rows and j for coulumns
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			Complex diff = A.get(i, j).subtract(B.get(i, j));
			out.set(i, j, diff);
		}
	}
	return true;
}

void transpose(Matrix& A, Matrix& out) {

	int r = A.getRows();
	int c = A.getCols();
	Matrix temp(c, r);							// temp keeps A safe if A and out are the same matrix
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			temp.set(j, i, A.get(i, j));
		}
	}
	out = temp;
}

bool sameSize(Matrix& A, Matrix& B) {

	if (A.getRows() <= 0 || A.getCols() <= 0) {
		return false;
	}
	if (A.getRows() == B.getRows() && A.getCols() == B.getCols()) {
		return true;
	}
	return false;
}

bool isSquare(Matrix& A) {

	if (A.getRows() <= 0 || A.getCols() <= 0) {
		return false;
	}
	if (A.getRows() == A.getCols()) {
		return true;
	}
	return false;
}

bool canMultiply(Matrix& A, Matrix& B) {

	if (A.getRows() <= 0 || A.getCols() <= 0 || B.getRows() <= 0 || B.getCols() <= 0) {
		return false;
	}
	if (A.getCols() == B.getRows()) {
		return true;
	}
	return false;
}
