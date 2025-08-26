//
//  main.cpp
//  2.6.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#include <iostream>
#include "Point.hpp"
#include "Line.hpp"
#include "Array.hpp"
#include "Circle.hpp"

int main()
{
	/* 1. full namespace for Point */
	Verzino::CAD::Point p(1.0, 2.0);
	std::cout << p.ToString() << '\n';
	
	/* 2. using declaration for a single class (Line) */
	using Verzino::CAD::Line;
	Line l(Verzino::CAD::Point(0, 0), p);
	std::cout << l.ToString() << '\n';
	
	/* 3. using directive for a whole namespace (Containers) */
	using namespace Verzino::Containers;
	Array arr(3);
	arr[0] = p;
	arr[1] = Verzino::CAD::Point(3, 3);
	std::cout << "arr[1] = " << arr[1].ToString() << '\n';
	
	/* 4. alias for the CAD namespace, then use Circle */
	namespace VC = Verzino::CAD;
	VC::Circle c(VC::Point(5, 5), 4.0);   // assuming Circle ctor (center,r)
	std::cout << c.ToString() << '\n';
	
	return 0;
}
