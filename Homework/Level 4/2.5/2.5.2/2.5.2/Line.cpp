//
//  Line.cpp
//  2.5.2
//
//  Created by Andrew Verzino on 6/29/25.
//

#include "Line.hpp"

/*---------------- Default constructor -------------------------------*/
Line::Line()
{
    m_p1 = Point();
    m_p2 = Point();
}

/*---------------- Custom constructor --------------------------------*/
Line::Line(const Point& p1, const Point& p2)
{
    m_p1 = p1;
    m_p2 = p2;
}

/*---------------- Copy constructor ----------------------------------*/
Line::Line(const Line& other)
{
    m_p1 = Point(other.P1().X(), other.P1().Y());
    m_p2 = Point(other.P2().X(), other.P2().Y());
}

/*---------------- Destructor ----------------------------------------*/
Line::~Line()
{
    
}

/*---------------- ToString ------------------------------------------*/
std::string Line::ToString() const
{
    std::ostringstream oss;
    oss << "Line: " << m_p1.ToString()
        << " ------ " << m_p2.ToString();
    return oss.str();
}

/*---------------- Length --------------------------------------------*/
double Line::Length() const
{
    return m_p1.Distance(m_p2);
}

/*---------------- Assignment operator -------------------------------*/
// Assigns the endpoints of another Line to this Line.
Line& Line::operator = (const Line& source)
{
    (*this).m_p1 = source.m_p1;
    (*this).m_p2 = source.m_p2;
    return *this;
}

/*---------------- Stream insertion operator -------------------------*/
// Outputs the string representation of the Line to the output stream.
std::ostream& operator<<(std::ostream& os, const Line& l)
{
    return os << "Line: " << l.m_p1 << " —— " << l.m_p2;
}
