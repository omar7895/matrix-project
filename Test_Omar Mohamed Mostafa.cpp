// Member 1
// Written by Member 1: trim, isDigitChar, isNumberText, toNumber, element, matrix
#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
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
};

class Matrix {
public:
    int rows, cols;
    Complex v[MAX][MAX];
};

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

// ================= tests =================
Matrix x;

int main() {
    // trim -> expected: hello
    {
        cout << trim("   hello   ") << endl;
    }

    // isDigitChar -> expected: 1
    {
        cout << isDigitChar('7') << endl;
    }

    // isNumberText -> expected: 1
    {
        cout << isNumberText("2.5") << endl;
    }

    // toNumber -> expected: 25
    {
        Parser p;
        double d;
        p.toNumber("25", d);
        cout << d << endl;
    }

    // element -> expected: 3 4
    {
        Parser p;
        Complex c;
        p.element("3+4i", c);
        cout << c.re << " " << c.im << endl;
    }

    // matrix -> expected: [1 2;3 4]
    {
        Parser p;
        p.matrix("[1 2;3 4]", x);
        printMatrix(x);
        cout << endl;
    }

    return 0;
}
