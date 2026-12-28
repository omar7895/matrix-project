// Member 5
// Written by Member 5: inverse, divide, isValid
// Needed from other members: size, findPivot, isZeroPivot, swapRows, reset, sub, mul, div, add, multiply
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

int findPivot(Matrix& m, int col) {
    int best = col;
    for (int i = col + 1; i < m.rows; i++)
        if (m.v[i][col].size() > m.v[best][col].size()) best = i;
    return best;
}

bool isZeroPivot(Matrix& original, int col, Complex pivot) {
    double biggest = 0;
    for (int i = 0; i < original.rows; i++)
        if (original.v[i][col].size() > biggest) biggest = original.v[i][col].size();
    return pivot.size() <= original.rows * 2.3e-16 * biggest;
}

void swapRows(Matrix& m, int a, int b) {
    for (int j = 0; j < m.cols; j++) {
        Complex t = m.v[a][j];
        m.v[a][j] = m.v[b][j];
        m.v[b][j] = t;
    }
}

bool isValid(Complex z) { return fabs(z.re) <= 1e308 && fabs(z.im) <= 1e308; }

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

class InverseDivide {
public:
    bool inverse(Matrix& a, Matrix& inv) {          // a = input matrix, inv = result
        if (a.rows != a.cols) return false;         // only square matrices have an inverse
        int n = a.rows;                             // size is n x n
        static Matrix m;                            // static because the matrix is too big for the stack
        m = a;                                      // work on a copy, keep the original
        inv.reset(n, n);                            // fill the result with zeros
        for (int i = 0; i < n; i++) inv.v[i][i] = Complex(1);// now it is the identity matrix

        for (int col = 0; col < n; col++) {         // go column by column
            int p = findPivot(m, col);              // row with the biggest value in this column
            if (isZeroPivot(a, col, m.v[p][col])) return false;// zero pivot: no inverse
            swapRows(m, p, col);                    // move the pivot row into place
            swapRows(inv, p, col);                  // same swap on inv

            Complex pivot = m.v[col][col];          // save it before the row changes
            for (int c = 0; c < n; c++) {
                m.v[col][c] = m.v[col][c].div(pivot);// makes the pivot equal 1
                inv.v[col][c] = inv.v[col][c].div(pivot);// same step on inv
            }
            for (int r = 0; r < n; r++) {           // clear the rest of the column
                if (r == col) continue;             // skip the pivot row
                Complex f = m.v[r][col];            // the factor to remove
                for (int c = 0; c < n; c++) {
                    m.v[r][c] = m.v[r][c].sub(f.mul(m.v[col][c]));// row r = row r - f * pivot row
                    inv.v[r][c] = inv.v[r][c].sub(f.mul(inv.v[col][c]));// same step on inv
                }
            }
        }
        return true;                                // done
    }

    bool divide(Matrix& a, Matrix& b, Matrix& out) {// A / B = A * inverse(B)
        if (a.cols != b.rows) return false;         // sizes must allow multiplication
        static Matrix inv;                          // holds inverse(B)
        if (!inverse(b, inv)) return false;         // B has no inverse: error
        BasicOps ops;                               // object from Member 3's class
        return ops.multiply(a, inv, out);           // multiply A by inverse(B)
    }
};

// ================= tests =================
Matrix x, z, y;

int main() {
    // inverse -> expected: [-2 1;1.5 -0.5]
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        InverseDivide id;
        id.inverse(x, z);
        printMatrix(z);
        cout << endl;
    }

    // divide -> expected: [3 -2;2 -1]
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        y.rows = 2; y.cols = 2;
    y.v[0][0] = 5; y.v[0][1] = 6;
    y.v[1][0] = 7; y.v[1][1] = 8;
        InverseDivide id;
        id.divide(x, y, z);
        printMatrix(z);
        cout << endl;
    }

    // isValid -> expected: 1
    {
        cout << isValid(Complex(5, 0)) << endl;
    }

    return 0;
}
