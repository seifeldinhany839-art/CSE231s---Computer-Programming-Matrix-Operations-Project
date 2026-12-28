#include <iostream>
#include "complex.h"
using namespace std;


int main()
{
	complex a(1.0f, 2.0f);
	complex b(3.0f, -5.0f);
	cout << "Addition " << a.add(b).tostring() << " ecpected : 4-3i\n";

	complex c(5.0f, 3.0f);
	complex d(2.0f, 3.0f);
	cout << "subtraction " << c.sub(d).tostring() << " expected 3\n";

	complex e(2.0f, 3.0f);
	complex f(1.0f, 4.0f);
	cout << "multiplecation " << e.mult(f).tostring() << " expected -10+11i\n";

	bool y = false;
	complex g(1.0f, 2.0f);
	complex h(1.0f, -1.0f);
	complex res = g.div(h, y);
	cout << "divesion " << res.tostring() << " ok " << y << " expected -0.5+1.5i\n";
	complex z(0.0f, 0.0f);
	complex k(5.0f, 2.0f);
	k.div(z,y);
	cout << "divesion by 0 : ok= " << y << " expexted ok=0\n";

	complex p(0.0f, 2.5f);
	cout << "imaginary only " << p.tostring() << " expected 2.5i\n";



	return 0; 
}