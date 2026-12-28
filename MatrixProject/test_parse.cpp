#include <iostream>
#include "Parser.h"
using namespace std;

int main() {
    cout << "=== Testing parseComplex ===" << endl;
    complex c;
    string complexTests[] = { "5", "-2.5", "i", "-i", "3i", "-2.5i", "3+4i", "-1.5-i", "abc", "3+4ii" };
    for (const string& t : complexTests) {
        if (parseComplex(t, c)) {
            cout << "[PASS] \"" << t << "\" -> " << c.tostring() << endl;
        }
        else {
            cout << "[ERROR] \"" << t << "\"" << endl;
        }
    }

    cout << "\n=== Testing parseMatrix ===" << endl;
    matrix m;
    string matOk = "[1 -2.5 3+4i;4 -i 6]";
    if (parseMatrix(matOk, m)) {
        cout << "[PASS] Size: " << m.getrows() << "x" << m.getcols() << endl;
        cout << "       (0,2) = " << m.getvalue(0, 2).tostring() << " (expected 3+4i)" << endl;
        cout << "       (1,1) = " << m.getvalue(1, 1).tostring() << " (expected -i)" << endl;
    }
    else {
        cout << "[FAIL] Valid matrix rejected!" << endl;
    }

    string matBadCols = "[1 -2.5 10;4 5.2]";
    cout << "Bad cols test: " << (parseMatrix(matBadCols, m) ? "FAIL (accepted)" : "PASS (ERROR)") << endl;

    string matBadBracket = "[1 2;3 4";
    cout << "Bad bracket test: " << (parseMatrix(matBadBracket, m) ? "FAIL (accepted)" : "PASS (ERROR)") << endl;

    cout << "\n=== Testing parsePositiveInt ===" << endl;
    int p;
    string intTests[] = { "1", "5", "0", "-2", "2.5", "3a" };
    for (const string& t : intTests) {
        if (parsePositiveInt(t, p)) {
            cout << "[PASS] \"" << t << "\" -> " << p << endl;
        }
        else {
            cout << "[ERROR] \"" << t << "\"" << endl;
        }
    }

    return 0;
}