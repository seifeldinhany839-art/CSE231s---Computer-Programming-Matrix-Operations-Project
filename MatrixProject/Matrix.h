#pragma once
#include <vector>
#include "Complex.h"
using namespace std;

class matrix {
private:
	int rows;
	int cols;
	vector<complex> data;

	bool validindex(int r, int c)
		const;

public:

	matrix(int r = 0, int c = 0);

	int getrows() const;
	int getcols() const;


	void setvalue(int r, int c, const complex& value);

	complex getvalue(int r, int c)
		const;


	matrix add(const matrix& other, bool& y)
		const;

	matrix sub(const matrix& other, bool& y)
		const;

	matrix transpose()
		const;

	matrix multiply(const matrix& other, bool& y) 
		const;

	matrix power(int n, bool& y)
		const;

	matrix inverse(bool& y) const;
	matrix divide(const matrix& other, bool& y) const;

	complex determinant(bool& y) const;

};
