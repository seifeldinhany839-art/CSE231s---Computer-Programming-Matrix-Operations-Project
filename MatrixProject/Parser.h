#pragma once
#include <string>
#include "Complex.h"
#include "Matrix.h"
using namespace std;

bool parseComplex(const string& str, complex& out);
bool parseMatrix(const string& str, matrix& out);
bool parsePositiveInt(const string& str, int& out);
