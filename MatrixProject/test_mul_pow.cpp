#include <iostream>
#include "Matrix.h"
using namespace std;

int main()
{
	bool y = false;

	matrix a(2, 2);
	a.setvalue(0, 0, complex(1.0f));
	a.setvalue(0, 1, complex(2.0f));
	a.setvalue(1, 0, complex(3.0f));
	a.setvalue(1, 1, complex(4.0f));

	matrix m = a.multiply(a, y);
	cout << "multiply " << m.getvalue(0, 0).tostring() << " " << m.getvalue(1, 1).tostring() << " ok " << y << " expected 7 22 ok 1\n";

	matrix p = a.power(3, y);
	cout << "power " << p.getvalue(0, 0).tostring() << " " << p.getvalue(1, 1).tostring() << " ok " << y << " expected 37 118 ok 1\n";

	matrix c(1, 1);
	c.setvalue(0, 0, complex(0.0f, 1.0f));
	cout << "complex power " << c.power(2, y).getvalue(0, 0).tostring() << " expected -1\n";

	matrix b(2, 3);
	b.multiply(b, y);
	cout << "bad multiply ok=" << y << " expected ok=0\n";

	b.power(2, y);
	cout << "bad power ok=" << y << " expected ok=0\n";

	return 0;
}