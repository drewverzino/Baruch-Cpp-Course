//
//  MoveVisitor.cpp
//  8.3
//
//  Created by Andrew Verzino on 7/18/25.
//

#include "MoveVisitor.hpp"

// Move a Circle by offset
void MoveVisitor::operator()(Circle& c) const
{
	Point center = c.CentrePoint();
	center.X(center.X() + m_dx);
	center.Y(center.Y() + m_dy);
	c.CentrePoint(center);
}

// Move a Line by offset
void MoveVisitor::operator()(Line& l) const
{
	Point p1 = l.P1();
	Point p2 = l.P2();
	p1.X(p1.X() + m_dx);
	p1.Y(p1.Y() + m_dy);
	p2.X(p2.X() + m_dx);
	p2.Y(p2.Y() + m_dy);
	l.P1(p1);
	l.P2(p2);
}

// Move a Point by offset
void MoveVisitor::operator()(Point& p) const
{
	p.X(p.X() + m_dx);
	p.Y(p.Y() + m_dy);
}
