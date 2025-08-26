//
//  Circle.cpp
//  2.6.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#include "Circle.hpp"
using Verzino::CAD::Circle;
using Verzino::CAD::Point;

/*---------------- Default constructor -------------------------------
  Initializes the circle with center at (0,0) and radius 1.0.
--------------------------------------------------------------------*/
Circle::Circle()
{
    m_centre = Point();
    m_radius = 1.0;
}

/*---------------- Custom constructor --------------------------------
  Initializes the circle with a given center point and radius.
--------------------------------------------------------------------*/
Circle::Circle(const Point& pt, const double r)
{
    m_centre = pt;
    m_radius = r;
}

/*---------------- Copy constructor ----------------------------------
  Creates a new Circle as a copy of another Circle.
--------------------------------------------------------------------*/
Circle::Circle(const Circle& other)
{
    m_centre = Point(other.CentrePoint().X(), other.CentrePoint().Y());
    m_radius = other.Radius();
}

/*---------------- Destructor ----------------------------------------
  Destructor for the Circle class. No dynamic memory to clean up.
--------------------------------------------------------------------*/
Circle::~Circle()
{
}

/*---------------- Diameter ------------------------------------------
  Calculates and returns the diameter of the circle (2 * radius).
--------------------------------------------------------------------*/
double Circle::Diameter() const
{
    return 2.0 * m_radius;
}

/*---------------- Area ----------------------------------------------
  Calculates and returns the area of the circle (π * r^2).
--------------------------------------------------------------------*/
double Circle::Area() const
{
    return m_radius * m_radius * M_PI;
}

/*---------------- Circumference -------------------------------------
  Calculates and returns the circumference of the circle (2 * π * r).
--------------------------------------------------------------------*/
double Circle::Circumference() const
{
    return M_PI * 2.0 * m_radius;
}

/*---------------- ToString ------------------------------------------
  Returns a string representation of the circle, including center and radius.
--------------------------------------------------------------------*/
std::string Circle::ToString() const
{
    std::ostringstream oss;
    oss << "Circle (Centre = " << m_centre.ToString()
        << ", r= " << m_radius << ")";
    return oss.str();
}

/*---------------- Assignment operator -------------------------------
  Assigns another circle's values to this one.
--------------------------------------------------------------------*/
Circle& Circle::operator = (const Circle& source)
{
    m_centre = source.m_centre;
    m_radius = source.m_radius;
    return *this;
}

/*---------------- Stream insertion operator -------------------------
  Overloads the << operator to allow easy printing of Circle objects.
--------------------------------------------------------------------*/
namespace Verzino
{
	namespace CAD
	{

		std::ostream& operator << (std::ostream& os, const Circle& c)
		{
			os << c.ToString();
			return os;
		}

	}
}
