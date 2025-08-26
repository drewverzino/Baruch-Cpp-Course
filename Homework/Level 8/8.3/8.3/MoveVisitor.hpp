//
//  MoveVisitor.hpp
//  8.3
//
//  Created by Andrew Verzino on 7/18/25.
//

#ifndef MoveVisitor_hpp
#define MoveVisitor_hpp

#include <stdio.h>
#include <boost/variant.hpp>
#include "Circle.hpp"
#include "Line.hpp"
#include "Point.hpp"

// Visitor class to move shapes by a given offset
class MoveVisitor : public boost::static_visitor<void>
{
private:
	double m_dx, m_dy;
public:
	// Constructor sets the offset
	MoveVisitor(double dx, double dy) : m_dx(dx), m_dy(dy) {}
	~MoveVisitor() {};
	
	void operator()(Point& p) const;
	void operator()(Line& l) const;
	void operator()(Circle& c) const;
};
#endif /* MoveVisitor_hpp */
