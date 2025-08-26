//
//  main.cpp
//  2.4.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#include <iostream>
#include "Point.hpp"

int main()
{
	using std::cout;
	using std::endl;

	/* ---- construction tests --------------------------------------*/
	Point p;                 /* default (0,0) */
	Point q(3.0, 4.0);       /* custom  (3,4) */
	Point r(q);              /* copy           */

	cout << "p : " << p.ToString() << endl;
	cout << "q : " << q.ToString() << endl;
	cout << "r : " << r.ToString() << " (copy of q)" << endl << endl;

	/* ---- operator –  (unary minus) -------------------------------*/
	cout << "-q : " << (-q).ToString() << endl << endl;

	/* ---- operator *  (scale) -------------------------------------*/
	Point qs = q * 2.0;
	cout << "q * 2  : " << qs.ToString() << endl;

	/* ---- operator += / *= ---------------------------------------*/
	q *= 0.5;                             /* scale-assign             */
	cout << "q *= 0.5 : " << q.ToString() << endl << endl;

	/* ---- operator +  (add) ---------------------------------------*/
	Point sum = p + q;
	cout << "p + q   : " << sum.ToString() << endl << endl;

	/* ---- operator ==  (equality) ---------------------------------*/
	cout << std::boolalpha;               /* print true/false         */
	cout << "q == r  ? " << (q == r) << endl;
	cout << "q == q  ? " << (q == q) << endl << endl;

	/* ---- operator =   (assignment) -------------------------------*/
	p = q;
	cout << "After p = q ⇒ p : " << p.ToString() << endl;

	return 0;
}
