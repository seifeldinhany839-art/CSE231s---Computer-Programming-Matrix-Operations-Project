#include "Parser.h"
#include <cstdlib>
#include <cctype>
#include <sstream>
#include <vector>

static bool isValidFloat(const string& s) {
    if (s.empty()) return false;
    size_t i = 0;
    if (s[i] == '+' || s[i] == '-') i++;
    if (i == s.size()) return false;

    bool hasDigit = false;
    bool hasDot = false;
    for (; i < s.size(); i++) {
        if (isdigit(static_cast<unsigned char>(s[i]))) {
            hasDigit = true;
        }
        else if (s[i] == '.' && !hasDot) {
            hasDot = true;
        }
        else {
            return false;
        }
    }
    return hasDigit;
}

bool parseComplex(const string& str, complex& out) {
    if (str.empty()) return false;

    for (char ch : str) {
        if (isspace(static_cast<unsigned char>(ch))) return false;
    }

    size_t iPos = str.find('i');
    if (iPos == string::npos) {
        if (!isValidFloat(str)) return false;
        out = complex(static_cast<float>(atof(str.c_str())), 0.0f);
        return true;
    }

    if (iPos != str.size() - 1) return false;

    string body = str.substr(0, str.size() - 1);

    if (body.empty() || body == "+") {
        out = complex(0.0f, 1.0f);
        return true;
    }
    if (body == "-") {
        out = complex(0.0f, -1.0f);
        return true;
    }

    size_t splitPos = string::npos;
    for (size_t i = 1; i < body.size(); i++) {
        if (body[i] == '+' || body[i] == '-') {
            splitPos = i;
        }
    }

    if (splitPos == string::npos) {
        if (!isValidFloat(body)) return false;
        out = complex(0.0f, static_cast<float>(atof(body.c_str())));
        return true;
    }

    string realPart = body.substr(0, splitPos);
    string imagPart = body.substr(splitPos);

    if (!isValidFloat(realPart)) return false;

    float r = static_cast<float>(atof(realPart.c_str()));
    float im = 0.0f;

    if (imagPart == "+") {
        im = 1.0f;
    }
    else if (imagPart == "-") {
        im = -1.0f;
    }
    else if (isValidFloat(imagPart)) {
        im = static_cast<float>(atof(imagPart.c_str()));
    }
    else {
        return false;
    }

    out = complex(r, im);
    return true;
}

bool parseMatrix(const string& str, matrix& out) {
    if (str.size() < 2 || str.front() != '[' || str.back() != ']') {
        return false;
    }

    string content = str.substr(1, str.size() - 2);
    if (content.empty()) return false;

    vector<vector<complex>> grid;
    size_t rowStart = 0;
    size_t expectedCols = 0;

    while (true) {
        size_t semiPos = content.find(';', rowStart);
        string rowStr = (semiPos == string::npos)
            ? content.substr(rowStart)
            : content.substr(rowStart, semiPos - rowStart);

        istringstream iss(rowStr);
        string token;
        vector<complex> currentRow;

        while (iss >> token) {
            complex c;
            if (!parseComplex(token, c)) {
                return false;
            }
            currentRow.push_back(c);
        }

        if (currentRow.empty()) return false;

        if (grid.empty()) {
            expectedCols = currentRow.size();
        }
        else if (currentRow.size() != expectedCols) {
            return false;
        }

        grid.push_back(currentRow);

        if (semiPos == string::npos) break;
        rowStart = semiPos + 1;
    }

    int rows = static_cast<int>(grid.size());
    int cols = static_cast<int>(expectedCols);

    if (rows < 1 || rows > 100 || cols < 1 || cols > 100) {
        return false;
    }

    out = matrix(rows, cols);
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            out.setvalue(r, c, grid[r][c]);
        }
    }
    return true;
}

bool parsePositiveInt(const string& str, int& out) {
    if (str.empty()) return false;

    for (char ch : str) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }

    long long val = 0;
    for (char ch : str) {
        val = val * 10 + (ch - '0');
        if (val > 1000000000LL) return false;
    }

    if (val <= 0) return false;

    out = static_cast<int>(val);
    return true;
}