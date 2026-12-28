// CSE231s - Matrix Operations
// + - * / ^ T D I on real and complex matrices (up to 100x100)

// ---------- Part 2 (Member 2): complex numbers and printing ----------
#include <iostream>
#include <string>
#include <cstdlib>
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

// number -> text with at most 4 decimals (same style as the PDF examples)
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

// ---------- Part 1 (Member 1): input parsing ----------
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

// true if c is one of the characters 0 to 9
bool isDigitChar(char c) { return c >= '0' && c <= '9'; }

// checks the shape of a number, like: -3   2.5   .5   1e-3
bool isNumberText(string s) {
    int n = s.length(), k = 0, digits = 0;
    if (k < n && (s[k] == '+' || s[k] == '-')) k++;
    while (k < n && isDigitChar(s[k])) { k++; digits++; }
    if (k < n && s[k] == '.') k++;
    while (k < n && isDigitChar(s[k])) { k++; digits++; }
    if (digits == 0) return false;
    if (k < n && (s[k] == 'e' || s[k] == 'E')) {
        k++;
        if (k < n && (s[k] == '+' || s[k] == '-')) k++;
        if (k >= n) return false;
        while (k < n && isDigitChar(s[k])) k++;
    }
    return k == n;
}

class Parser {
public:
    bool toNumber(string s, double& x) {
        if (!isNumberText(s)) return false;
        x = atof(s.c_str());
        return fabs(x) <= 1e308;  // reject numbers too big for double
    }

    bool element(string t, Complex& z) {
        z = Complex();
        int last = t.length() - 1;
        int pos = -1;
        for (int k = 0; k <= last; k++)
            if (t[k] == 'i' || t[k] == 'I') {
                pos = k;
                break;
            }
        if (pos == -1) return toNumber(t, z.re);
        if (pos != last) return false;
        t.erase(last);

        // find the sign between the real and imaginary parts
        int split = 0;
        for (int k = last - 1; k >= 1; k--)
            if ((t[k] == '+' || t[k] == '-') && t[k - 1] != 'e' && t[k - 1] != 'E') {
                split = k;
                break;
            }

        if (split > 0 && !toNumber(t.substr(0, split), z.re)) return false;
        string im = t.substr(split);
        if (im == "" || im == "+") z.im = 1;
        else if (im == "-") z.im = -1;
        else return toNumber(im, z.im);
        return true;
    }

    bool matrix(string line, Matrix& m) {
        string s = trim(line);
        int n = s.length();
        if (n < 3 || s[0] != '[' || s[n - 1] != ']') return false;

        m.rows = 0;
        m.cols = 0;
        int count = 0;
        string word = "";
        for (int k = 1; k < n; k++) {
            char ch = s[k];
            bool endRow = (ch == ';' || k == n - 1);
            if (!endRow && ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                word += ch;
                continue;
            }
            if (word != "") {
                if (m.rows >= MAX || count >= MAX) return false;
                if (!element(word, m.v[m.rows][count])) return false;
                count++;
                word = "";
            }
            if (endRow) {
                if (count == 0) return false;
                if (m.rows > 0 && count != m.cols) return false;
                m.cols = count;
                m.rows++;
                count = 0;
            }
        }
        return true;
    }
};

// ---------- Part 3 (Member 3): add, subtract, transpose, multiply ----------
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

// ---------- Part 4 (Member 4): determinant and power ----------
int findPivot(Matrix& m, int col) {
    int best = col;
    for (int i = col + 1; i < m.rows; i++)
        if (m.v[i][col].size() > m.v[best][col].size()) best = i;
    return best;
}

// a pivot this small (compared with its original column) is only rounding error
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

// ---------- Part 5 (Member 5): inverse, divide, main ----------
class InverseDivide {
public:
    // inverse using Gauss-Jordan elimination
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

    // division = multiply by the inverse
    bool divide(Matrix& a, Matrix& b, Matrix& out) {// A / B = A * inverse(B)
        if (a.cols != b.rows) return false;         // sizes must allow multiplication
        static Matrix inv;                          // holds inverse(B)
        if (!inverse(b, inv)) return false;         // B has no inverse: error
        BasicOps ops;                               // object from Member 3's class
        return ops.multiply(a, inv, out);           // multiply A by inverse(B)
    }
};

// global because the matrices are large
Matrix a, b, res;                                   // first input, second input, result

// inf or nan means the number was too big for double
bool isValid(Complex z) { return fabs(z.re) <= 1e308 && fabs(z.im) <= 1e308; }

bool run() {                                        // returns false on any error
    string line, op;                                // line = input text, op = operator
    Parser parser;                                  // reads matrices (Member 1)
    BasicOps basic;                                 // + - * T (Member 3)
    DetPower dp;                                    // D and ^ (Member 4)
    InverseDivide inv;                              // I and / (Member 5)

    if (!getline(cin, line) || !getline(cin, op) || !parser.matrix(line, a)) return false;// read matrix 1 and the operator
    op = trim(op);                                  // remove spaces around the operator

    if (op == "T") {                                // transpose
        basic.transpose(a, res);
    }
    else if (op == "D") {                         // determinant: the result is one number
        Complex det;
        if (!dp.determinant(a, det) || !isValid(det)) return false;
        printValue(det);
        return true;                                // done
    }
    else if (op == "I") {                         // inverse
        if (!inv.inverse(a, res)) return false;
    }
    else if (op == "^") {                         // power: the exponent is on the next line
        if (!getline(cin, line) || !dp.power(a, line, res)) return false;
    }
    else if (op == "+" || op == "-" || op == "*" || op == "/") {// these need a second matrix
        if (!getline(cin, line) || !parser.matrix(line, b)) return false;
        bool ok;                                    // did the operation succeed?
        if (op == "*") ok = basic.multiply(a, b, res);
        else if (op == "/") ok = inv.divide(a, b, res);
        else ok = basic.addSub(a, b, res, op[0]);   // op[0] is '+' or '-'
        if (!ok) return false;                      // wrong sizes or no inverse
    }
    else {
        return false;                               // unknown operator
    }

    for (int i = 0; i < res.rows; i++)              // check every value is a real number
        for (int j = 0; j < res.cols; j++)
            if (!isValid(res.v[i][j])) return false;

    printMatrix(res);                               // print the result (Member 2)
    return true;
}

int main() {
    if (!run()) cout << "ERROR";                    // the only place that prints ERROR
    return 0;
}