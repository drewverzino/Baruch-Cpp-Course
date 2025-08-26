//
//  Point.cpp
//  2.6.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#include "Point.hpp"
#include <iostream>
#include <cmath>

using Verzino::CAD::Point;

/*---------------- Default constructor -------------------------------
  Initializes the point at (0,0).
--------------------------------------------------------------------*/
Point::Point()
{
    m_x = 0.0;
    m_y = 0.0;
}

/*---------------- Custom constructor --------------------------------
  Initializes the point at (x, y).
--------------------------------------------------------------------*/
Point::Point(double x, double y)
{
    m_x = x;
    m_y = y;
}

/*---------------- Copy constructor ----------------------------------
  Creates a new Point as a copy of another Point.
--------------------------------------------------------------------*/
Point::Point(const Point& other)
{
    m_x = other.X();
    m_y = other.Y();
}

/*---------------- Single-value constructor --------------------------
  Initializes both coordinates to x.
--------------------------------------------------------------------*/
Point::Point(double x)
{
    m_x = x;
    m_y = x;
}

/*---------------- Destructor ----------------------------------------
  Destructor for the Point class. No dynamic memory to clean up.
--------------------------------------------------------------------*/
Point::~Point()
{
}

/*---------------- ToString ------------------------------------------
  Returns a string representation of the point.
--------------------------------------------------------------------*/
std::string Point::ToString() const
{
    std::ostringstream oss;
    oss << "Point (" << m_x << ", " << m_y << ")";
    return oss.str();
}

/*---------------- Distance (from origin) ----------------------------
  Calculates and returns the distance from the origin (0,0).
--------------------------------------------------------------------*/
double Point::Distance() const
{
    return std::sqrt(m_x * m_x + m_y * m_y);
}

/*---------------- Distance (to another point) -----------------------
  Calculates and returns the distance to another point.
--------------------------------------------------------------------*/
double Point::Distance(const Point& p) const
{
    double dx = m_x - p.X();
    double dy = m_y - p.Y();
    return std::sqrt(dx * dx + dy * dy);
}

/*---------------- Operator Overloading ------------------------------
  Implements arithmetic and assignment operators for Point.
--------------------------------------------------------------------*/

// Unary minus operator: returns a point with negated coordinates
Point Point::operator - () const
{
    return Point(-m_x, -m_y);
}

// Scalar multiplication: returns a point scaled by a factor
Point Point::operator * (double factor) const
{
    return Point(m_x * factor, m_y * factor);
}

// Addition: returns the sum of two points
Point Point::operator + (const Point& p) const
{
    return Point(m_x + p.m_x, m_y + p.m_y);
}

// Equality: checks if two points are equal
bool Point::operator == (const Point& p) const
{
    return m_x == p.m_x && m_y == p.m_y;
}

// Assignment operator: assigns another point's values to this one
Point& Point::operator = (const Point& source)
{
    if (this == &source)
    {
        return *this;
    }
    m_x = source.m_x;
    m_y = source.m_y;
    return *this;
}

// Compound assignment for scaling
Point& Point::operator *= (double factor)
{
    m_x *= factor;
    m_y *= factor;
    return *this;
}

/*---------------- Global Operator Overloading -----------------------
  Implements global operator for scalar multiplication (factor * Point).
--------------------------------------------------------------------*/
namespace Verzino
{
	namespace CAD
	{

		Point operator * (double factor, const Point& p)
		{
			return Point(p.X() * factor, p.Y() * factor);
		}

		/*---------------- Stream Insertion Operator -------------------------
		  Overloads the << operator to allow easy printing of Point objects.
		--------------------------------------------------------------------*/
		std::ostream& operator << (std::ostream& os, const Point& p)
		{
			os << "Point(" << p.m_x << ", " << p.m_y << ")";
			return os;
		}

	}
}
