#include "Complex.h"
#include <cmath>
#include <iostream>
#include <cstdlib>
#include <sstream>
#include <iomanip>
using namespace std;

Complex::Complex(double r, double i) {
    real = r;
    imag = i;
}

Complex::Complex() {
    real = 0;
    imag = 0;
}

double Complex::getReal() {
    return real;
}

double Complex::getImag() {
    return imag;
}

// Add function
Complex Complex:: add(Complex other) {
    return Complex(real + other.real, imag + other.imag);
}

// Subtract function
Complex Complex::subtract(Complex other) {
    return Complex(real - other.real, imag - other.imag);
}

// Multiplication using this rule (a + bi)(c + di) = (ac - bd) + (ad + bc)i
Complex Complex::multiply(Complex other) {
    double r = (real * other.real) - (imag * other.imag);
    double i = (real * other.imag) + (imag * other.real);
    return Complex(r, i);
}

// Division using this rule (a+bi)/(c+di) = (ac+bd)/(cc+dd) + i(bc-ad)/(cc+dd)
bool Complex::divide(Complex other, Complex& result) {
    double denom = (other.real * other.real) + (other.imag * other.imag);
    if (denom == 0) {  // only a real zero is refused, a very small divisor is still valid
        return false; // division by zero
    }
    double r = ((real * other.real) + (imag * other.imag)) / denom;
    double i = ((imag * other.real) - (real * other.imag)) / denom;
    result = Complex(r, i);
    return true;
}
/*
we can call division function by:
complex ans; a.divide(b, ans); to avoid divsion by 0 you can check the bool return value of the function first
*/

// Absolute value of complex no.
double Complex::abs() {
    return sqrt((real * real) + (imag * imag));
}

// Test if complex no. is 0 or not
bool Complex::isZero() {
    return (fabs(real) < EPS) && (fabs(imag) < EPS);
}

// Test if 2 comlex numbers are equal
bool Complex::equals(Complex other) {
    return (fabs(real - other.real) < EPS) && (fabs(imag - other.imag) < EPS);
}
// function to check if part before 'i' (if i exists) is a valid real number 
bool isValidNumber(string s, double& val) {
    if (s.empty() || s.find(' ') != string::npos) {
        return false;
    }
    // allow only number characters, so "nan", "inf" and "0x10" are rejected
    if (s.find_first_not_of("0123456789.+-eE") != string::npos) {
        return false;
    }
    char* end = NULL;  //pointer to store address of first character strtod stopped reading and converting at
    val = strtod(s.c_str(), &end);  //strtod converts c-style string to double, c_str converts string to c-style string
    return (*end == '\0') && isfinite(val); //any c-style string ends with '\0'

}

// functon that converts a double number to a string and rounds it to 4 decimals, removes extra zeros, and changes -0 to 0
string formatFloat(double v) {
    if (fabs(v) < EPS) {
        return "0";
    }
    ostringstream temporary; //stores formatted output in memory so we can later on turn it into a string
    temporary << fixed << setprecision(4) << v; //fixed ensures no notations like e and only decimals, setprecision rounds to 4 decimal places
    string s = temporary.str();  //converts temporary variable to a normal string and stores it in s

    while (s.find('.') != string::npos && s[s.length() - 1] == '0') {
        s.erase(s.length() - 1); //to remove extra zeros like 1.7000
    }
    if (s[s.length() - 1] == '.') {
        s.erase(s.length() - 1); //if number was 1.0000 it should be 1 not 1.
    }
    if (s == "-0") {  
        return "0";
    }
    return s;
}

// Converts text like "3-4i", "-i", or "5.2" into a Complex number
bool Complex::parse(string token, Complex& out) {
    if (token.empty()) {
        return false;
    }

    // If no i then it must be a valid real number
    if (token.find('i') == string::npos) {
        double r;
        if (!isValidNumber(token, r)) {
            return false;
        }
        out = Complex(r, 0);
        return true;
    }

    // If string has 'i' then 'i' must be at end of string
    if (token[token.length() - 1] != 'i') {
        return false;
    }

    string body = token.substr(0, token.length() - 1); // remove the 'i' at the end

    // Deal with 'i', "+i", "-i"
    if (body == "" || body == "+") {
        out = Complex(0, 1);
        return true;
    }
    if (body == "-") {
        out = Complex(0, -1);
        return true;
    }

    // Look for a '+' or '-' that separates real and imaginary parts (it should skip index 0 since it can just be sign of real part
    int splitPos = -1;
    for (int i = 1; i < (int)body.length(); i++) {
        bool isExponentSign = (body[i - 1] == 'e' || body[i - 1] == 'E'); // like 1e-3
        if ((body[i] == '+' || body[i] == '-') && !isExponentSign) {
            splitPos = i; //remember index of seperating sign
        }
    }

    // No split sign so only imaginary like "4i" or "-4i"
    if (splitPos == -1) {
        double im;
        if (!isValidNumber(body, im)) {
            return false;
        }
        out = Complex(0, im);
        return true;
    }

    // Both real and imag parts (e.g. "3+4i", "-3-i")
    string realPart = body.substr(0, splitPos);
    string imagPart = body.substr(splitPos);

    double r, im;
    if (!isValidNumber(realPart, r)) {
        return false;
    }
    if (imagPart == "+") {
        im = 1;
    }
    else if (imagPart == "-") {
        im = -1;
    }
    else if (!isValidNumber(imagPart, im)) {
        return false;
    }

    out = Complex(r, im);
    return true;
}

// Formats Complex into clean text with no extra spaces
string Complex::toString() {
    // compare the rounded text, so 0.00001 counts as zero like it prints
    bool realZero = formatFloat(real) == "0";
    bool imagZero = formatFloat(imag) == "0";

    if (imagZero) {
        return formatFloat(real);
    }
    if (realZero) {
        if (formatFloat(imag) == "1") return "i";
        if (formatFloat(imag) == "-1") return "-i";
        return formatFloat(imag) + "i";
    }

    string res = formatFloat(real);
    if (imag > 0) {
        if (formatFloat(imag) == "1") res += "+i";
        else res += "+" + formatFloat(imag) + "i";
    }
    else {
        if (formatFloat(imag) == "-1") res += "-i";
        else res += formatFloat(imag) + "i"; // '-' is already inside formatFloat
    }
    return res;
}

// Prints the formatted Complex number
void Complex::display() {
    cout << toString();
}