#include "Complex.h"
#include <cmath>
#include <iostream>
#include <cstdlib>
#include <sstream>
#include <iomanip>
using namespace std;

Complex::Complex(float r, float i) {
    real = r;
    imag = i;
}

Complex::Complex() {
    real = 0;
    imag = 0;
}

float Complex::getReal() {
    return real;
}

float Complex::getImag() {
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
    float r = (real * other.real) - (imag * other.imag);
    float i = (real * other.imag) + (imag * other.real);
    return Complex(r, i);
}

// Division using this rule (a+bi)/(c+di) = (ac+bd)/(cc+dd) + i(bc-ad)/(cc+dd)
bool Complex::divide(Complex other, Complex& result) {
    float denom = (other.real * other.real) + (other.imag * other.imag);
    if (denom < EPS * EPS) {  // EPS*EPS because if denom is too small but not 0 it may be considered as 0
        return false; // division by zero
    }
    float r = ((real * other.real) + (imag * other.imag)) / denom;
    float i = ((imag * other.real) - (real * other.imag)) / denom;
    result = Complex(r, i);
    return true;
}
/*
we can call division function by:
complex ans; a.divide(b, ans); to avoid divsion by 0 you can check the bool return value of the function first
*/

// Absolute value of complex no.
float Complex::abs() {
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
bool isValidNumber(string s, float& val) {
    if (s.empty() || s.find(' ') != string::npos) {
        return false;
    }
    char* end = NULL;  //pointer to store address of first character strtod stopped reading and converting at
    val = (float)strtod(s.c_str(), &end);  //strtod converts c-style string to double, c_str converts string to c-style string
    return (*end == '\0'); //any c-style string ends with '\0'

}

// functon that converts a float number to a string and rounds it to 4 decimals, removes extra zeros, and changes -0 to 0
string formatFloat(float v) {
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
        float r;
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
    for (int i = 1; i < body.length(); i++) {
        if (body[i] == '+' || body[i] == '-') {
            splitPos = i; //remember index of seperating sign
        }
    }

    // No split sign so only imaginary like "4i" or "-4i"
    if (splitPos == -1) {
        float im;
        if (!isValidNumber(body, im)) {
            return false;
        }
        out = Complex(0, im);
        return true;
    }

    // Both real and imag parts (e.g. "3+4i", "-3-i")
    string realPart = body.substr(0, splitPos);
    string imagPart = body.substr(splitPos);

    float r, im;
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
    bool realZero = fabs(real) < EPS;
    bool imagZero = fabs(imag) < EPS;

    if (imagZero) {
        return formatFloat(real);
    }
    if (realZero) {
        if (fabs(imag - 1) < EPS) return "i";
        if (fabs(imag + 1) < EPS) return "-i";
        return formatFloat(imag) + "i";
    }

    string res = formatFloat(real);
    if (imag > 0) {
        if (fabs(imag - 1) < EPS) res += "+i";
        else res += "+" + formatFloat(imag) + "i";
    }
    else {
        if (fabs(imag + 1) < EPS) res += "-i";
        else res += formatFloat(imag) + "i"; // '-' is already inside formatFloat
    }
    return res;
}

// Prints the formatted Complex number
void Complex::display() {
    cout << toString();
}