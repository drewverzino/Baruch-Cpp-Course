//
//  Point.cpp
//  2.2.2
//
//  Created by Andrew Verzino on 6/23/25.
//

#include "Point.hpp"

/*---------------- default constructor --------------------------------*/
Point::Point()
{
	m_x = 0;
	m_y = 0;
}

/*---------------- destructor -----------------------------------------*/
Point::~Point()
{
	
}

/*---------------- ToString() -----------------------------------------*/
std::string Point::ToString() const
{
	std::ostringstream oss;
	oss << "Point (" << m_x << ", " << m_y << ")";
	return oss.str();
}

/*---------------- distance to origin --------------------------------*/
double Point::DistanceOrigin() const
{
	double squared_sum = m_x * m_x + m_y * m_y;
	return std::sqrt(squared_sum);
}

/*---------------- distance to another point -------------------------*/
double Point::Distance(Point p) const
{
	double dx = m_x - p.GetX();
	double dy = m_y - p.GetY();
	return std::sqrt(dx * dx + dy * dy);
}
