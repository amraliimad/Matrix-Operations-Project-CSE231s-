#ifndef COMPLEX_H
#define COMPLEX_H

#include <string>
using namespace std;

const double EPS = 1e-6;
const double PIVOT_EPS = 1e-10; // a pivot this small compared to its row counts as zero

class Complex {
private:
    double real;
    double imag;

public:
    Complex(double r, double i);
    Complex();
    double getReal();
    double getImag();

    Complex add(Complex other);
    Complex subtract(Complex other);
    Complex multiply(Complex other);
    bool divide(Complex other, Complex& result);

    double abs();
    bool isZero();
    bool equals(Complex other);

    static bool parse(string token, Complex& out);
    string toString();
    void display();
};

#endif