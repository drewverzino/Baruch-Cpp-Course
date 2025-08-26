//
//  Circle.cpp
//  2.3.7
//
//  Created by Andrew Verzino on 6/23/25.
//

#include "Circle.hpp"

/*---------------- default constructor --------------------------------*/
Circle::Circle()
{
	m_centre = Point();
	m_radius = 1.0;
}

/*---------------- custom constructor ---------------------------------*/
Circle::Circle(const Point& pt, const double r)
{
	m_centre = pt;
	m_radius = r;
}

/*---------------- copy constructor -----------------------------------*/
Circle::Circle(const Circle& other)
{
	m_centre = Point(other.CentrePoint().X(), other.CentrePoint().Y());
	m_radius = other.Radius();
}

/*---------------- destructor -----------------------------------------*/
Circle::~Circle()
{
	
}

/*---------------- Diameter -----------------------------------------*/
double Circle::Diameter() const
{
	return 2.0 * m_radius;
}

/*---------------- Area -----------------------------------------*/
double Circle::Area() const
{
	return m_radius * m_radius * M_PI;
}

/*---------------- Circumference -----------------------------------------*/
double Circle::Circumference() const
{
	return M_PI * 2.0 * m_radius;
}

/*---------------- ToString() -----------------------------------------*/
std::string Circle::ToString() const
{
	std::ostringstream oss;
	oss << "Circle (Centre = " << m_centre.ToString()
	<< ", r= " << m_radius << ")";
	return oss.str();
}
