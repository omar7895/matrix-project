#pragma once
// CSE231s - Matrix Operations: + - * / ^ T D I (real and complex, up to 100x100)
#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include <sstream>
#include <iomanip>
using namespace std;

const int MAX = 100;

// Complex number with the four basic operations
class Complex {
public:
    double re, im;
    Complex(double r = 0, double i = 0) {
        re = r;
        im = i;
    }
    Complex add(Complex o) { return Complex(re + o.re, im + o.im); }
    Complex sub(Complex o) { return Complex(re - o.re, im - o.im); }
    Complex mul(Complex o) {
        return Complex(re * o.re - im * o.im, re * o.im + im * o.re);
    }
    Complex div(Complex o) {
        double x = o.re, y = o.im;
        double d = x * x + y * y;
        return Complex(((re * x + im * y) / d), ((im * x - re * y) / d));
    }
    double size() { return sqrt((double)re * re + (double)im * im); }
};

// Matrices are large: keep them global or static, not on the stack
class Matrix {
public:
    int rows, cols;
    Complex v[MAX][MAX];
    void reset(int r, int c) {
        rows = r;
        cols = c;
        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++)
                v[i][j] = Complex();
    }
};

// Part 1 (Member 1): input parsing
string trim(string s);
bool isDigitChar(char c);
bool isNumberText(string s);
class Parser {
public:
    bool toNumber(string s, double& x);
    bool element(string t, Complex& z);
    bool matrix(string line, Matrix& m);
};

// Part 2 (Member 2): printing (at most 4 decimals)
string formatNumber(double x);
void printValue(Complex z);
void printMatrix(Matrix& m);

// Part 3 (Member 3): add, subtract, transpose, multiply
class BasicOps {
public:
    bool addSub(Matrix& a, Matrix& b, Matrix& out, char op);
    void transpose(Matrix& a, Matrix& out);
    bool multiply(Matrix& a, Matrix& b, Matrix& out);
};

// Part 4 (Member 4): determinant and power
int findPivot(Matrix& m, int col);
// true if the pivot is only rounding error
bool isZeroPivot(Matrix& original, int col, Complex pivot);
void swapRows(Matrix& m, int a, int b);
class DetPower {
public:
    bool determinant(Matrix& a, Complex& det);
    bool power(Matrix& a, string text, Matrix& out);
};

// Part 5 (Member 5): returns false if there is no inverse
class InverseDivide {
public:
    bool inverse(Matrix& a, Matrix& inv);
    bool divide(Matrix& a, Matrix& b, Matrix& out);
};
