//
//  main.cpp
//  2.5.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#include <iostream>
#include "Point.hpp"

int main()
{
	/* --------- single Points on the heap --------------------------*/
	Point* p0 = new Point();                 /* default (0,0) */
	Point* p1 = new Point(3.0, 4.0);         /* (x,y) ctor    */
	Point* p2 = new Point(*p1);              /* copy ctor     */
	
	std::cout << "*p0  = " << *p0 << '\n';
	std::cout << "*p1  = " << *p1 << '\n';
	std::cout << "*p2  = " << *p2 << "  (copy of p1)\n";
	
	/* call member fn via pointer ----------------------------------*/
	std::cout << "Distance p1→origin = " << p1->Distance() << '\n';
	std::cout << "Distance p1→p2     = " << p1->Distance(*p2) << '\n';
	
	/* clean-up single objects -------------------------------------*/
	delete p0;
	delete p1;
	delete p2;
	
	/* --------- dynamic array of Points ---------------------------*/
	std::size_t n = 0;
	std::cout << "\nEnter dynamic array size : ";
	std::cin  >> n;
	
	/* new[] uses ONLY the default ctor on each element */
	Point* arr = new Point[n];
	
	for (std::size_t i = 0; i < n; ++i)
	{
		/* implicit integer-to-double conversion — no cast needed */
		arr[i].X(i);          // i  → double
		arr[i].Y(i * 2.0);    // i * 2.0 promotes to double automatically

		std::cout << "arr[" << i << "] = " << arr[i] << '\n';
	}
	
	/* Must use delete[]  (square brackets) for arrays! */
	delete[] arr;
	
	return 0;
}

