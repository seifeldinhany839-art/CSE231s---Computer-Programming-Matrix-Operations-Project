#include <iostream>
#include <string>
#include "Parser.h"
using namespace std;

string readline()
{
	string s;
	getline(cin, s);
	size_t first = s.find_first_not_of(" \t\r");
	if (first == string::npos)
	{
		return "";
	}
	size_t last = s.find_last_not_of(" \t\r");
	return s.substr(first, last - first + 1);
}

void printmatrix(const matrix& m)
{
	cout << "[";
	for (int r = 0; r < m.getrows(); r++)
	{
		if (r > 0)
		{
			cout << ";";
		}
		for (int c = 0; c < m.getcols(); c++)
		{
			if (c > 0)
			{
				cout << " ";
			}
			cout << m.getvalue(r, c).tostring();
		}
	}
	cout << "]" << endl;
}

int error()
{
	cout << "ERROR" << endl;
	return 0;
}

int main()
{
	matrix a;
	if (!parseMatrix(readline(), a))
	{
		return error();
	}

	string op = readline();
	matrix result;
	bool y = false;

	if (op == "+" || op == "-" || op == "*" || op == "/")
	{
		matrix b;
		if (!parseMatrix(readline(), b))
		{
			return error();
		}

		if (op == "+")
		{
			result = a.add(b, y);
		}
		else if (op == "-")
		{
			result = a.sub(b, y);
		}
		else if (op == "*")
		{
			result = a.multiply(b, y);
		}
		else
		{
			result = a.divide(b, y);
		}
	}
	else if (op == "^")
	{
		int n = 0;
		if (!parsePositiveInt(readline(), n))
		{
			return error();
		}
		result = a.power(n, y);
	}
	else if (op == "T")
	{
		result = a.transpose();
		y = true;
	}
	else if (op == "I")
	{
		result = a.inverse(y);
	}
	else if (op == "D")
	{
		complex det = a.determinant(y);
		if (!y)
		{
			return error();
		}
		cout << det.tostring() << endl;
		return 0;
	}
	else
	{
		return error();
	}

	if (!y)
	{
		return error();
	}

	printmatrix(result);
	return 0;
}
