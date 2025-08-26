//
//  main.cpp
//  2.4.2
//
//  Created by Andrew Verzino on 6/29/25.
//

#include <iostream>
#include "Point.hpp"
#include "Line.hpp"
#include "Circle.hpp"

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

	/* ---- Line tests -----------------------------------------------*/
	Line l(p, q);
	cout << "Line l(p, q) : " << l << endl;

	Circle c(p, 5.0);
	cout << "Circle c(5.0) : " << c << endl;

	return 0;
}

