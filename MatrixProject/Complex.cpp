#include<iostream>
#include<cmath>
#include "complex.h"
#include<sstream>
using namespace std;


complex::complex(float r, float i) : real(r), imag(i) {}

void complex::setreal(float r)
{
	real = r;
}
float complex::getreal() const
{
	return real;
}

void complex::setimag(float i)
{
	imag = i;
}
float complex::getimag() const
{
	return imag;
}



complex complex::add(const complex& other) const
{
	return complex(real + other.real, imag + other.imag);
}

complex complex::sub(const complex& other) const
{
	return complex(real - other.real, imag - other.imag);
}

complex complex::mult(const complex& other) const
{
	float r = real * other.real - imag * other.imag;
	float i = real * other.imag + imag * other.real;
	
	return complex(r, i);
}

complex complex::div(const complex& other, bool& y)const
{
	if (other.ifzero())
	{
		y = false;
	
		return complex(0.0f, 0.0f);
	}

	float denominator = other.real * other.real + other.imag * other.imag;
	float r = (real * other.real + imag * other.imag)/ denominator;
	float i = (imag * other.real - real * other.imag)/ denominator;
	y = true;

	return complex(r, i);
}

float complex::magnitude() const
{
	return sqrt(real * real + imag * imag);
}

bool complex::ifzero(float epsilon)const
{
	return magnitude()<epsilon;
}

string formatfloat(float val)
{
	val = round(val * 10000.0f)/10000.0f;
	if (fabs(val) < 1e-6f)
	{
		val = 0.0f;
	}
	ostringstream ss;
	ss << val;
	return ss.str();
}

string complex::tostring() const
{
	float r = real;
	if (fabs(real) < 5e-5f)
	{
		r=0.0f;
	}

	float i = imag;
	if (fabs(imag) < 5e-5f)
	{
		i = 0.0f;
	}
	if (i == 0.0f)
	{
		return formatfloat(r);
	}

	if (r == 0.0f)
	{
		if (i == 1.0f)
		{
			return "i";
		}

		if (i == -1.0f)
		{
			return "-i";
		}
		return formatfloat(i) + "i";
	}

	string res = formatfloat(r);
	if (i > 0.0f)
	{
		res += "+";
		if (i == 1.0f)
		{
			res += "i";
		}
		else
		{
			res+=formatfloat(i) + "i";
		}
	}
	else
	{
		if (i == -1.0f)
		{
			res +="-i";
		}
		else
		{
			res += formatfloat(i) + "i";
		}
	}
	return res;

}