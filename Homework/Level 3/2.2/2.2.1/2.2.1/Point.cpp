//
//  Point.cpp
//  2.2.1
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