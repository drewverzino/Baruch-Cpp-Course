//
//  main.cpp
//  2.3.6
//
//  Created by Andrew Verzino on 6/23/25.
//

#include <iostream>
#include "Circle.hpp"

int main()
{
	/* Creating test circle point */
	Circle c(Point(1.0, 2.0), 5.0);
	
	/* Testing new utility methods of Circle class */
	std::cout << c.ToString() << std::endl;
	std::cout << "Diameter      = " << c.Diameter() << std::endl;
	std::cout << "Area          = " << c.Area() << std::endl;
	std::cout << "Circumference = " << c.Circumference() << std::endl;
	
	return 0;
}
