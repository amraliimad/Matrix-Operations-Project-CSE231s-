#ifndef COMPLEX_H
#define COMPLEX_H

#include <string>
using namespace std;

const float EPS = 1e-6f;

class Complex {
private:
    float real;
    float imag;

public:
    Complex(float r, float i);
    Complex();
    float getReal();
    float getImag();

    Complex add(Complex other);
    Complex subtract(Complex other);
    Complex multiply(Complex other);
    bool divide(Complex other, Complex& result);

    float abs();
    bool isZero();
    bool equals(Complex other);

    static bool parse(string token, Complex& out);
    string toString();
    void display();
};

#endif