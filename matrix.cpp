#include "Matrix.h"
#include <iostream>
#include <sstream>
#include <cctype>

using namespace std;

bool Matrix::parseMatrix(string input, Matrix& m) {

    while (!input.empty() &&
           isspace(static_cast<unsigned char>(input.front()))) {
        input.erase(input.begin());
    }

    while (!input.empty() &&
           isspace(static_cast<unsigned char>(input.back()))) {
        input.pop_back();
    }

    if (input.empty() || input.front() != '[' || input.back() != ']') {
        return false;
    }

    input = input.substr(1, input.length() - 2);

    stringstream rowStream(input);
    string rowStr;

    int r = 0;
    int expectedCols = -1;

    Matrix temp;

    while (getline(rowStream, rowStr, ';')) {

        if (r >= MAX_SIZE) return false;

        stringstream colStream(rowStr);
        string token;
        int c = 0;

        while (colStream >> token) {

            if (c >= MAX_SIZE) return false;

            Complex val;

            if (!Complex::parse(token, val)) {
                return false;
            }

            temp.set(r, c, val);
            c++;
        }

        if (c == 0) return false;

        if (expectedCols == -1) {
            expectedCols = c;
        }
        else if (c != expectedCols) {
            return false;
        }

        r++;
    }

    if (r == 0 || expectedCols <= 0) return false;

    temp.setSize(r, expectedCols);

    m = temp;

    return true;
}

string Matrix::toString() {

    string result = "[";

    for (int r = 0; r < rows; r++) {

        for (int c = 0; c < cols; c++) {

            result += data[r][c].toString();

            if (c < cols - 1) {
                result += " ";
            }
        }

        if (r < rows - 1) {
            result += ";";
        }
    }

    result += "]";

    return result;
}

void Matrix::printMatrix() {
    cout << toString() << endl;
}