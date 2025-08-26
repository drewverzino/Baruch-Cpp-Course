//
//  main.cpp
//  2.3.1
//
//  Created by Andrew Verzino on 6/23/25.
//

#include <iostream>
#include "Point.hpp"

int main(void)
{
	/* Creating example points */
	Point p(3.0, 4.0);
	Point q(3.0, 12.0);
	
	/* Testing creation of new points */
	std::cout << p.ToString() << std::endl;
	std::cout << q.ToString() << std::endl;
	
	/* Testing distance functions */
	std::cout << "Distance p -> origin : " << p.DistanceOrigin() << std::endl;
	std::cout << "Distance p -> q      : " << p.Distance(q) << std::endl;
	return 0;
}
