// Member 3
// Written by Member 3: addSub, transpose, multiply
// Needed from other members: add, sub, reset, mul
#include <iostream>
#include <string>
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

class BasicOps {
public:
    bool addSub(Matrix& a, Matrix& b, Matrix& out, char op) {
        if (a.rows != b.rows || a.cols != b.cols) return false;
        out.reset(a.rows, a.cols);
        for (int i = 0; i < a.rows; i++)
            for (int j = 0; j < a.cols; j++) {
                if (op == '+') out.v[i][j] = a.v[i][j].add(b.v[i][j]);
                else out.v[i][j] = a.v[i][j].sub(b.v[i][j]);
            }
        return true;
    }

    void transpose(Matrix& a, Matrix& out) {
        out.reset(a.cols, a.rows);
        for (int i = 0; i < a.rows; i++)
            for (int j = 0; j < a.cols; j++)
                out.v[j][i] = a.v[i][j];
    }

    bool multiply(Matrix& a, Matrix& b, Matrix& out) {
        if (a.cols != b.rows) return false;
        static Matrix temp;  // so out can be the same matrix as a or b
        temp.reset(a.rows, b.cols);
        for (int i = 0; i < a.rows; i++)
            for (int j = 0; j < b.cols; j++)
                for (int k = 0; k < a.cols; k++)
                    temp.v[i][j] = temp.v[i][j].add(a.v[i][k].mul(b.v[k][j]));
        out = temp;
        return true;
    }
};

// ================= tests =================
Matrix x, y, z;

int main() {
    // addSub -> expected: [6 8;10 12]
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        y.rows = 2; y.cols = 2;
    y.v[0][0] = 5; y.v[0][1] = 6;
    y.v[1][0] = 7; y.v[1][1] = 8;
        BasicOps ops;
        ops.addSub(x, y, z, '+');
        printMatrix(z);
        cout << endl;
    }

    // transpose -> expected: [1 3;2 4]
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        BasicOps ops;
        ops.transpose(x, z);
        printMatrix(z);
        cout << endl;
    }

    // multiply -> expected: [19 22;43 50]
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        y.rows = 2; y.cols = 2;
    y.v[0][0] = 5; y.v[0][1] = 6;
    y.v[1][0] = 7; y.v[1][1] = 8;
        BasicOps ops;
        ops.multiply(x, y, z);
        printMatrix(z);
        cout << endl;
    }

    return 0;
}
