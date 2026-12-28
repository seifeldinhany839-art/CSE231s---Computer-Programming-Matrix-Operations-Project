#include <iostream>
#include "Matrix.h"
using namespace std;

int main()
{
	bool ok = false;

	
	matrix m1(2, 2);
	m1.setvalue(0, 0, complex(1.0f, 0.0f));
	m1.setvalue(0, 1, complex(-2.5f, 0.0f));
	m1.setvalue(1, 0, complex(4.0f, 0.0f));
	m1.setvalue(1, 1, complex(5.2f, 0.0f));
	complex d1 = m1.determinant(ok);
	cout << "Test 1 (2x2 Real): " << d1.tostring() << " | ok=" << ok << " | Expected: 15.2\n";

	
	matrix m2(3, 3);
	m2.setvalue(0, 0, complex(6, 0)); m2.setvalue(0, 1, complex(1, 0)); m2.setvalue(0, 2, complex(1, 0));
	m2.setvalue(1, 0, complex(4, 0)); m2.setvalue(1, 1, complex(-2, 0)); m2.setvalue(1, 2, complex(5, 0));
	m2.setvalue(2, 0, complex(2, 0)); m2.setvalue(2, 1, complex(8, 0)); m2.setvalue(2, 2, complex(7, 0));
	complex d2 = m2.determinant(ok);
	cout << "Test 2 (3x3 Real): " << d2.tostring() << " | ok=" << ok << " | Expected: -306\n";

	
	matrix m3(2, 2);
	m3.setvalue(0, 0, complex(1, 1)); m3.setvalue(0, 1, complex(2, 0));
	m3.setvalue(1, 0, complex(3, 0)); m3.setvalue(1, 1, complex(4, -1));
	complex d3 = m3.determinant(ok);
	cout << "Test 3 (2x2 Complex): " << d3.tostring() << " | ok=" << ok << " | Expected: -1+3i\n";

	
	matrix m4(2, 2);
	m4.setvalue(0, 0, complex(1, 0)); m4.setvalue(0, 1, complex(2, 0));
	m4.setvalue(1, 0, complex(2, 0)); m4.setvalue(1, 1, complex(4, 0));
	complex d4 = m4.determinant(ok);
	cout << "Test 4 (Singular): " << d4.tostring() << " | ok=" << ok << " | Expected: 0\n";

	
	matrix m5(2, 3);
	m5.determinant(ok);
	cout << "Test 5 (Non-square ERROR): ok=" << ok << " | Expected: ok=0\n";

	return 0;
}