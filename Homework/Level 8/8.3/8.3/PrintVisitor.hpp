//
//  PrintVisitor.hpp
//  8.3
//
//  Created by Andrew Verzino on 7/18/25.
//

#include <stdio.h>
#include <boost/variant.hpp>
#include "Circle.hpp"
#include "Line.hpp"
#include "Point.hpp"

// Visitor class to print shapes
class PrintVisitor : public boost::static_visitor<>
{
public:
	~PrintVisitor() {}

	void operator()(const Point& p) const { std::cout << p << std::endl; }
	void operator()(const Line& l) const { std::cout << l << std::endl; }
	void operator()(const Circle& c) const { std::cout << c << std::endl; }
};
