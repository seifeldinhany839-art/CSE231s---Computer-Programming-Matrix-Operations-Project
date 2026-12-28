#pragma once 
#include <iostream>
#include <string>
using namespace std;



class complex
{
	private:
		
		float real;
		float imag;

	public:
		
		complex(float r =0, float i=0);

		void  setreal(float r);
		float getreal() const;
		void  setimag(float i);
		float getimag() const;


		complex add (const complex& other) const;
		complex sub (const complex& other) const;
		complex mult(const complex& other) const;
		complex div (const complex& other , bool& y) const;


		float  magnitude() const;
		bool   ifzero(float epsilon = 1e-6f) const;
		string tostring() const;

};