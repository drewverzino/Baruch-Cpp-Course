//
//  Point.cpp
//  2.3.2
//
//  Created by Andrew Verzino on 6/23/25.
//

#include "Point.hpp"

/*---------------- default constructor --------------------------------*/
Point::Point()
{
	m_x = 0;
	m_y = 0;
	std::cout << "Calling Point default constructor." << std::endl;
}

/*---------------- custom constructor ---------------------------------*/
Point::Point(double x, double y)
{
	m_x = x;
	m_y = y;
	std::cout << "Calling Point custom constructor." << std::endl;
}

/*---------------- copy constructor -----------------------------------*/
Point::Point(const Point& other)
{
	m_x = other.GetX();
	m_y = other.GetY();
	std::cout << "Calling Point copy constructor." << std::endl;
}

/*---------------- destructor -----------------------------------------*/
Point::~Point()
{
	std::cout << "Calling Point destructor." << std::endl;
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
double Point::Distance(const Point& p) const
{
	double dx = m_x - p.GetX();
	double dy = m_y - p.GetY();
	return std::sqrt(dx * dx + dy * dy);
}
