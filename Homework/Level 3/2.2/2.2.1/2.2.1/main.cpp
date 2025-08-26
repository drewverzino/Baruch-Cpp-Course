//
//  main.cpp
//  2.2.1
//
//  Created by Andrew Verzino on 6/23/25.
//

#include <iostream>
#include "Point.hpp"

int main(void)
{
	Point p = Point();	/* Use of default constructor */
	
	double x, y;
	
	std::cout << "Enter x and y: ";
	std::cin >> x >> y;		/* Obtaining user input for x, y */
	
	p.SetX(x);	/* Setting x value using setter */
	p.SetY(y);	/* Setting y value using setter */
	
	/* Testing creation of new points */
	std::cout << p.ToString() << std::endl;
	std::cout << "Point X-value using Getter: " << p.GetX() << std::endl;
	std::cout << "Point Y-value using Getter: " << p.GetY() << std::endl;
	
	return 0;
}
