//
//  Line.cpp
//  2.3.5
//
//  Created by Andrew Verzino on 6/23/25.
//

#include "Line.hpp"

/*---------------- default constructor --------------------------------*/
Line::Line()
{
	m_p1 = Point();
	m_p2 = Point();
}

/*---------------- custom constructor ---------------------------------*/
Line::Line(const Point& p1, const Point& p2)
{
	m_p1 = p1;
	m_p2 = p2;
}

/*---------------- copy constructor -----------------------------------*/
Line::Line(const Line& other)
{
	m_p1 = Point(other.P1().X(), other.P1().Y());
	m_p2 = Point(other.P2().X(), other.P2().Y());
}

/*---------------- destructor -----------------------------------------*/
Line::~Line()
{
	
}

/*---------------- ToString() -----------------------------------------*/
std::string Line::ToString() const
{
	std::ostringstream oss;
	oss << "Line: " << m_p1.ToString()
	<< " ------ " << m_p2.ToString();
	return oss.str();
}

/*---------------- Length -----------------------------------------*/
double Line::Length() const
{
	return m_p1.Distance(m_p2);
}

