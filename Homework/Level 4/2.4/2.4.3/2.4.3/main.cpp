//
//  main.cpp
//  2.4.3
//
//  Created by Andrew Verzino on 6/29/25.
//

#include <iostream>
#include "Point.hpp"

int main()
{
	using std::cout;
	using std::endl;

	/* ---- Construction tests --------------------------------------*/
	Point p;                     // default  (0,0)
	Point q(3.0, 4.0);           // custom   (3,4)
	Point r(q);                  // copy

	cout << "p : " << p << endl;
	cout << "q : " << q << endl;
	cout << "r : " << r << " (copy of q)\n\n";

	/* ---- Unary minus ---------------------------------------------*/
	cout << "-q : " << -q << endl << endl;

	/* ---- Scaling --------------------------------------------------*/
	cout << "q * 2      : " << (q * 2.0) << endl;
	cout << "2.5 * q    : " << (2.5 * q) << endl << endl;

	/* ---- Compound scale-assign -----------------------------------*/
	q *= 0.5;
	cout << "After q *= 0.5 → q : " << q << endl << endl;

	/* ---- Addition -------------------------------------------------*/
	cout << "p + q      : " << (p + q) << endl << endl;

	/* ---- Equality -------------------------------------------------*/
	cout << std::boolalpha;
	cout << "q == r ? " << (q == r) << endl;
	cout << "q == q ? " << (q == q) << endl << endl;

	/* ---- Assignment ----------------------------------------------*/
	p = q;
	cout << "After p = q → p : " << p << endl;

	/* ---- Implicit Experiment -------------------------------------*/
	Point z(1.0, 1.0);
	if (z==Point(1.0)) cout<<"Equal!"<<endl;
	else cout<<"Not equal"<<endl;

	return 0;
}

