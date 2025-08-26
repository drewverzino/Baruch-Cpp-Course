//
//  main.cpp
//  2.2.2
//
//  Created by Andrew Verzino on 6/23/25.
//

#include <iostream>
#include "Point.hpp"

int main(void)
{
	/* Creating example points */
	Point p = Point();
	Point q = Point();

	/* Setting values for example points */
	p.SetX(3);
	p.SetY(4);

	q.SetX(3);
	q.SetY(4);

	/* Testing creation of new points */
	std::cout << p.ToString() << std::endl;
	std::cout << q.ToString() << std::endl;
	
	/* Testing distance functions */
	std::cout << "Distance p -> origin : " << p.DistanceOrigin() << std::endl;
	std::cout << "Distance p -> q      : " << p.Distance(q) << std::endl;;
	return 0;
}
