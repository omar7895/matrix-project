// Member 4
// Written by Member 4: findPivot, isZeroPivot, swapRows, determinant, power
// Needed from other members: size, sub, mul, div, trim, isDigitChar, add, reset, multiply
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

string trim(string s) {
    while (s.length() > 0 && (s[0] == ' ' || s[0] == '\t' || s[0] == '\r' || s[0] == '\n'))
        s.erase(0, 1);
    while (s.length() > 0) {
        char last = s[s.length() - 1];
        if (last != ' ' && last != '\t' && last != '\r' && last != '\n') break;
        s.erase(s.length() - 1);
    }
    return s;
}

bool isDigitChar(char c) { return c >= '0' && c <= '9'; }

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

class DetPower {
public:
    bool determinant(Matrix& a, Complex& det) {
        if (a.rows != a.cols) return false;
        static Matrix m;
        m = a;
        det = Complex(1);
        for (int i = 0; i < m.rows; i++) {
            int p = findPivot(m, i);
            if (isZeroPivot(a, i, m.v[p][i])) {
                det = Complex();
                return true;
            }
            if (p != i) {
                swapRows(m, p, i);
                det = Complex(-det.re, -det.im);
            }
            det = det.mul(m.v[i][i]);
            for (int r = i + 1; r < m.rows; r++) {
                Complex f = m.v[r][i].div(m.v[i][i]);
                for (int c = i + 1; c < m.cols; c++)
                    m.v[r][c] = m.v[r][c].sub(f.mul(m.v[i][c]));
            }
        }
        return true;
    }

    bool power(Matrix& a, string text, Matrix& out) {
        string t = trim(text);
        int start = 0;
        if (t.length() > 0 && t[0] == '+') start = 1;
        if (start >= (int)t.length()) return false;
        int e = 0;
        for (int k = start; k < (int)t.length(); k++) {
            if (!isDigitChar(t[k]) || e > 100000000) return false;
            e = e * 10 + (t[k] - '0');  // add the next digit
        }
        if (e <= 0 || e > 1000000000 || a.rows != a.cols) return false;

        BasicOps ops;
        static Matrix base;
        base = a;
        out.reset(a.rows, a.rows);
        for (int i = 0; i < a.rows; i++) out.v[i][i] = Complex(1);
        while (e > 0) {
            if (e % 2 == 1) ops.multiply(out, base, out);
            e /= 2;
            if (e > 0) ops.multiply(base, base, base);
        }
        return true;
    }
};

// ================= tests =================
Matrix x, z;

int main() {
    // findPivot -> expected: 1
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        cout << findPivot(x, 0) << endl;
    }

    // isZeroPivot -> expected: 1
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        cout << isZeroPivot(x, 0, Complex(0)) << endl;
    }

    // swapRows -> expected: [3 4;1 2]
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        swapRows(x, 0, 1);
        printMatrix(x);
        cout << endl;
    }

    // determinant -> expected: -2
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        DetPower dp;
        Complex d;
        dp.determinant(x, d);
        printValue(d);
        cout << endl;
    }

    // power -> expected: [7 10;15 22]
    {
        x.rows = 2; x.cols = 2;
    x.v[0][0] = 1; x.v[0][1] = 2;
    x.v[1][0] = 3; x.v[1][1] = 4;
        DetPower dp;
        dp.power(x, "2", z);
        printMatrix(z);
        cout << endl;
    }

    return 0;
}
