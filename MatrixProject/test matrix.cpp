#include <iostream>
#include "Matrix.h"
using namespace std;

int main()
{
	bool y = false;

	matrix a(2, 2);
	matrix b(2, 2);
	a.setvalue(0, 0, complex(1.0f, 2.0f));
	b.setvalue(0, 0, complex(3.0f, -5.0f));

	matrix s = a.add(b, y);
	cout << "addition" << s.getvalue(0, 0).tostring() << "ok" << y << "expected 4-3i ok 1\n";

	matrix d = a.sub(b, y);
	cout << "subtraction" << d.getvalue(0, 0).tostring() << "ok" << y << "expected -2+7i ok 1\n";

	matrix m(2, 3);
	m.setvalue(0, 2, complex(5.0f, 1.0f));
	matrix t = m.transpose();
	cout << "transpose size" << t.getrows() << "x" << t.getcols() << "expected 3x2\n";
	cout << "transpose value" << t.getvalue(2, 0).tostring() << "expected 5+i\n";

	a.add(m, y);
	cout << "different sizes : ok=" << y << "expected ok=0\n";

	matrix big(101, 1);
	cout << "size over 100 : rows=" << big.getrows() << "expected 0\n";

	return 0;
}