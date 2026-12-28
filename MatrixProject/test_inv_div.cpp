#include <iostream>
#include "Matrix.h"
using namespace std;

int main()
{
	bool y = false;

	matrix a(2, 2);
	a.setvalue(0, 0, complex(4.0f));
	a.setvalue(0, 1, complex(7.0f));
	a.setvalue(1, 0, complex(2.0f));
	a.setvalue(1, 1, complex(6.0f));

	matrix inv = a.inverse(y);
	cout << "inverse " << inv.getvalue(0, 0).tostring() << " " << inv.getvalue(0, 1).tostring() << " " << inv.getvalue(1, 0).tostring() << " " << inv.getvalue(1, 1).tostring() << " ok " << y << " expected 0.6 -0.7 -0.2 0.4 ok 1\n";

	matrix c(1, 1);
	c.setvalue(0, 0, complex(0.0f, 1.0f));
	cout << "complex inverse " << c.inverse(y).getvalue(0, 0).tostring() << " expected -i\n";

	matrix p(2, 2);
	p.setvalue(0, 1, complex(1.0f));
	p.setvalue(1, 0, complex(1.0f));
	inv = p.inverse(y);
	cout << "row swap " << inv.getvalue(0, 1).tostring() << " " << inv.getvalue(1, 0).tostring() << " ok " << y << " expected 1 1 ok 1\n";

	matrix d = a.divide(a, y);
	cout << "divide " << d.getvalue(0, 0).tostring() << " " << d.getvalue(0, 1).tostring() << " " << d.getvalue(1, 0).tostring() << " " << d.getvalue(1, 1).tostring() << " ok " << y << " expected 1 0 0 1 ok 1\n";

	matrix s(3, 3);
	for (int i = 0; i < 9; i++)
	{
		s.setvalue(i / 3, i % 3, complex(i + 1.0f));
	}
	s.inverse(y);
	cout << "singular inverse ok=" << y << " expected ok=0\n";

	a.divide(s, y);
	cout << "bad divide ok=" << y << " expected ok=0\n";

	matrix b(2, 3);
	b.inverse(y);
	cout << "non square inverse ok=" << y << " expected ok=0\n";

	matrix z(2, 2);
	z.setvalue(0, 0, complex(1.0f, 1.0f));
	z.setvalue(0, 1, complex(2.0f));
	z.setvalue(1, 0, complex(3.0f));
	z.setvalue(1, 1, complex(4.0f, -1.0f));
	inv = z.inverse(y);
	cout << "complex 2x2 " << inv.getvalue(0, 0).tostring() << " ok " << y << " expected -0.7-1.1i ok 1\n";

	return 0;
}