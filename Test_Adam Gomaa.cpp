// Member 2
// Written by Member 2: add, sub, mul, div, size, reset, formatNumber, printValue, printMatrix
#include <iostream>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>
using namespace std;

const int MAX = 100;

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
        double x = o.re, y = o.im;  // double so that squaring does not overflow
        double d = x * x + y * y;
        return Complex(((re * x + im * y) / d), ((im * x - re * y) / d));
    }
    double size() { return sqrt((double)re * re + (double)im * im); }
};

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

string formatNumber(double x) {
    ostringstream ss;
    ss << fixed << setprecision(4) << x;
    string t = ss.str();
    if (t.find('.') != string::npos) {
        while (t[t.length() - 1] == '0') t.erase(t.length() - 1);
        if (t[t.length() - 1] == '.') t.erase(t.length() - 1);
    }
    if (t == "-0") t = "0";
    return t;
}

void printValue(Complex z) {
    string re = formatNumber(z.re), im = formatNumber(z.im);

    if (im == "0") {
        cout << re;
        return;
    }
    if (re != "0") {
        cout << re;
        if (im[0] != '-') cout << "+";
    }
    if (im == "1") cout << "i";
    else if (im == "-1") cout << "-i";
    else cout << im << "i";
}

void printMatrix(Matrix& m) {
    cout << "[";
    for (int i = 0; i < m.rows; i++) {
        if (i > 0) cout << ";";
        for (int j = 0; j < m.cols; j++) {
            if (j > 0) cout << " ";
            printValue(m.v[i][j]);
        }
    }
    cout << "]";
}

// ================= tests =================
Matrix x;

int main() {
    // add -> expected: 4 6
    {
        Complex a(1, 2), b(3, 4);
        Complex c = a.add(b);
        cout << c.re << " " << c.im << endl;
    }

    // sub -> expected: 4 5
    {
        Complex a(5, 7), b(1, 2);
        Complex c = a.sub(b);
        cout << c.re << " " << c.im << endl;
    }

    // mul -> expected: -5 10
    {
        Complex a(1, 2), b(3, 4);
        Complex c = a.mul(b);
        cout << c.re << " " << c.im << endl;
    }

    // div -> expected: 2 3
    {
        Complex a(4, 6), b(2, 0);
        Complex c = a.div(b);
        cout << c.re << " " << c.im << endl;
    }

    // size -> expected: 5
    {
        Complex a(3, 4);
        cout << a.size() << endl;
    }

    // reset -> expected: 2 3 0
    {
        x.reset(2, 3);
        cout << x.rows << " " << x.cols << " " << x.v[0][0].re << endl;
    }

    // formatNumber -> expected: 2.5
    {
        cout << formatNumber(2.5) << endl;
    }

    // printValue -> expected: 3-4i
    {
        printValue(Complex(3, -4));
        cout << endl;
    }

    // printMatrix -> expected: [1 2;3 4]
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        printMatrix(x);
        cout << endl;
    }

    return 0;
}
