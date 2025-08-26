//
//  Line.cpp
//  2.6.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#include "Line.hpp"
using Verzino::CAD::Line;
using Verzino::CAD::Point;

/*---------------- Default constructor -------------------------------
  Initializes the line with both endpoints at (0,0).
--------------------------------------------------------------------*/
Line::Line()
{
    m_p1 = Point();
    m_p2 = Point();
}

/*---------------- Custom constructor --------------------------------
  Initializes the line with given endpoints.
--------------------------------------------------------------------*/
Line::Line(const Point& p1, const Point& p2)
{
    m_p1 = p1;
    m_p2 = p2;
}

/*---------------- Copy constructor ----------------------------------
  Creates a new Line as a copy of another Line.
--------------------------------------------------------------------*/
Line::Line(const Line& other)
{
    m_p1 = Point(other.P1().X(), other.P1().Y());
    m_p2 = Point(other.P2().X(), other.P2().Y());
}

/*---------------- Destructor ----------------------------------------
  Destructor for the Line class. No dynamic memory to clean up.
--------------------------------------------------------------------*/
Line::~Line()
{
}

/*---------------- ToString ------------------------------------------
  Returns a string representation of the line, including endpoints.
--------------------------------------------------------------------*/
std::string Line::ToString() const
{
    std::ostringstream oss;
    oss << "Line: " << m_p1.ToString()
        << " ------ " << m_p2.ToString();
    return oss.str();
}

/*---------------- Length --------------------------------------------
  Calculates and returns the length of the line segment.
--------------------------------------------------------------------*/
double Line::Length() const
{
    return m_p1.Distance(m_p2);
}

/*---------------- Assignment operator -------------------------------
  Assigns another line's values to this one.
--------------------------------------------------------------------*/
Line& Line::operator = (const Line& source)
{
    m_p1 = source.m_p1;
    m_p2 = source.m_p2;
    return *this;
}

/*---------------- Stream insertion operator -------------------------
  Overloads the << operator to allow easy printing of Line objects.
--------------------------------------------------------------------*/
namespace Verzino
{
	namespace CAD
	{

		std::ostream& operator << (std::ostream& os, const Line& l)
		{
			os << "Line: " << l.m_p1 << " —— " << l.m_p2;
			return os;
		}

	}
}
