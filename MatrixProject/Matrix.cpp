#include "Matrix.h"

bool matrix::validindex(int r, int c)
const {
	return r >= 0 && r < rows && c >= 0 && c < cols;
}

matrix::matrix(int r, int c) : rows(0), cols(0)
{
	if (r >= 1 && r <= 100 && c >= 1 && c <= 100)
	{
		rows = r;
		cols = c;
		data.resize(r * c);
	}
}

int matrix::getrows()
const {
	return rows;
}

int matrix::getcols()
const {
	return cols;
}

void matrix::setvalue(int r, int c, const complex& value)
{
	if (validindex(r, c))
	{
		data[r * cols + c] = value;
	}
}

complex matrix::getvalue(int r, int c)
const {
	if (validindex(r, c))
	{
		return data[r * cols + c];
	}
	return complex();
}

matrix matrix :: add(const matrix& other, bool& y)
const {
	y = rows == other.rows && cols == other.cols;
	if (!y)
	{
		return matrix();
	}

	matrix result(rows, cols);
	for (int i = 0; i < rows * cols; i++)
	{
		result.data[i] = data[i].add(other.data[i]);
	}
	return result;
}

matrix matrix::sub(const matrix& other, bool& y)
const {
	y = rows == other.rows && cols == other.cols;
	if (!y)
	{
		return matrix();
	}

	matrix result(rows, cols);
	for (int i = 0; i < rows * cols; i++)
	{
		result.data[i] = data[i].sub(other.data[i]);
	}
	return result;
}

matrix matrix::transpose()
const {
	matrix result(cols, rows);
	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < cols; c++)
		{
			result.setvalue(c, r, getvalue(r, c));
		}
	}
	return result;
}

matrix matrix::multiply(const matrix& other, bool& y)
const {
	y = cols == other.rows;
	if (!y)
	{
		return matrix();
	}

	matrix result(rows, other.cols);
	for (int r = 0; r < rows; r++)
	{
		for (int c = 0; c < other.cols; c++)
		{
			complex sum;
			for (int k = 0; k < cols; k++)
			{
				sum = sum.add(getvalue(r, k).mult(other.getvalue(k, c)));
			}
			result.setvalue(r, c, sum);
		}
	}
	return result;
}

matrix matrix::power(int n, bool& y)
const {
	y = rows == cols;
	if (!y)
	{
		return matrix();
	}

	matrix result(rows, cols);
	for (int i = 0; i < rows; i++)
	{
		result.setvalue(i, i, complex(1.0f));
	}

	matrix base = *this;
	while (n > 0)
	{
		if (n % 2 == 1)
		{
			result = result.multiply(base, y);
		}
		n = n / 2;
		if (n > 0)
		{
			base = base.multiply(base, y);
		}
	}
	return result;
}
complex matrix::determinant(bool& y) const
{
	
	if (rows != cols || rows == 0)
	{
		y = false;
		return complex(0.0f, 0.0f);
	}

	int n = rows;
	matrix temp = *this; 
	complex det(1.0f, 0.0f);
	int swaps = 0;

	for (int i = 0; i < n; i++)
	{
		
		int pivotRow = i;
		float maxMag = temp.getvalue(i, i).magnitude();

		for (int r = i + 1; r < n; r++)
		{
			float mag = temp.getvalue(r, i).magnitude();
			if (mag > maxMag)
			{
				maxMag = mag;
				pivotRow = r;
			}
		}

		
		if (temp.getvalue(pivotRow, i).ifzero())
		{
			y = true;
			return complex(0.0f, 0.0f);
		}

		
		if (pivotRow != i)
		{
			for (int c = i; c < n; c++)
			{
				complex tmpVal = temp.getvalue(i, c);
				temp.setvalue(i, c, temp.getvalue(pivotRow, c));
				temp.setvalue(pivotRow, c, tmpVal);
			}
			swaps++;
		}

		
		complex pivot = temp.getvalue(i, i);
		det = det.mult(pivot);

		
		for (int r = i + 1; r < n; r++)
		{
			bool divOk = true;
			complex factor = temp.getvalue(r, i).div(pivot, divOk);

			for (int c = i + 1; c < n; c++)
			{
				complex newVal = temp.getvalue(r, c).sub(factor.mult(temp.getvalue(i, c)));
				temp.setvalue(r, c, newVal);
			}
		}
	}

	
	if (swaps % 2 != 0)
	{
		det = det.mult(complex(-1.0f, 0.0f));
	}

	y = true;
	return det;
}

matrix matrix::inverse(bool& y) const
{
	if (rows != cols || rows == 0)
	{
		y = false;
		return matrix();
	}

	matrix work = *this;
	matrix result(rows, cols);
	for (int i = 0; i < rows; i++)
	{
		result.setvalue(i, i, complex(1.0f));
	}

	for (int col = 0; col < cols; col++)
	{
		int pivotRow = col;
		float maxMagnitude = work.getvalue(col, col).magnitude();
		for (int row = col + 1; row < rows; row++)
		{
			float magnitude = work.getvalue(row, col).magnitude();
			if (magnitude > maxMagnitude)
			{
				maxMagnitude = magnitude;
				pivotRow = row;
			}
		}

		complex pivot = work.getvalue(pivotRow, col);
		if (pivot.ifzero())
		{
			y = false;
			return matrix();
		}

		if (pivotRow != col)
		{
			for (int c = 0; c < cols; c++)
			{
				complex workValue = work.getvalue(col, c);
				work.setvalue(col, c, work.getvalue(pivotRow, c));
				work.setvalue(pivotRow, c, workValue);

				complex resultValue = result.getvalue(col, c);
				result.setvalue(col, c, result.getvalue(pivotRow, c));
				result.setvalue(pivotRow, c, resultValue);
			}
			pivot = work.getvalue(col, col);
		}

		for (int c = 0; c < cols; c++)
		{
			bool divOk = false;
			complex normalizedWork = work.getvalue(col, c).div(pivot, divOk);
			if (!divOk)
			{
				y = false;
				return matrix();
			}
			work.setvalue(col, c, normalizedWork);

			complex normalizedResult = result.getvalue(col, c).div(pivot, divOk);
			if (!divOk)
			{
				y = false;
				return matrix();
			}
			result.setvalue(col, c, normalizedResult);
		}

		for (int row = 0; row < rows; row++)
		{
			if (row == col)
			{
				continue;
			}

			complex factor = work.getvalue(row, col);
			for (int c = 0; c < cols; c++)
			{
				work.setvalue(row, c, work.getvalue(row, c).sub(factor.mult(work.getvalue(col, c))));
				result.setvalue(row, c, result.getvalue(row, c).sub(factor.mult(result.getvalue(col, c))));
			}
		}
	}

	y = true;
	return result;
}

matrix matrix::divide(const matrix& other, bool& y) const
{
	if (other.rows != other.cols || other.rows == 0 || cols != other.rows)
	{
		y = false;
		return matrix();
	}

	bool inverseOk = false;
	matrix otherInverse = other.inverse(inverseOk);
	if (!inverseOk)
	{
		y = false;
		return matrix();
	}

	return multiply(otherInverse, y);
}