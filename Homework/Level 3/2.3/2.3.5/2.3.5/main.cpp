//
//  main.cpp
//  2.3.5
//
//  Created by Andrew Verzino on 6/23/25.
//

#include <iostream>
#include "Point.hpp"
#include "Line.hpp"

int main()
{
	/* Creating example point objects */
	Point a(0.0, 0.0);
	Point b(3.0, 4.0);
	
	/* Creating test line object */
	Line l(a, b);
	
	/* Testing methods of Line class */
	std::cout << l.ToString() << std::endl;;
	std::cout << "Length = " << l.Length() << std::endl;
	
	return 0;
}
