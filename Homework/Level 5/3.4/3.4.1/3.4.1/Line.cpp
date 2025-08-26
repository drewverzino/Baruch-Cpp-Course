//
//  Line.cpp
//  3.4.1
//
//  Created by Andrew Verzino on 7/2/25.
//

#include "Line.hpp"

/*---------------- Default constructor -------------------------------*/
Line::Line(): m_p1(Point()), m_p2(Point())
{
    /* Default constructor initializes both points to (0,0) */
    std::cout << "Calling Line default constructor." << std::endl;
}

/*---------------- Custom constructor --------------------------------*/
Line::Line(const Point& p1, const Point& p2): m_p1(p1), m_p2(p2)
{
    /* Custom constructor initializes the line with two given points */
    std::cout << "Calling Line custom constructor." << std::endl;
}


/*---------------- Copy constructor ----------------------------------*/
Line::Line(const Line& other): m_p1(other.P1()), m_p2(other.P2())
{
    /* Copy constructor initializes the line with the points from another line */
    std::cout << "Calling Line copy constructor." << std::endl;
}

/*---------------- Destructor ----------------------------------------*/
Line::~Line() 
{
    std::cout << "Calling Line destructor." << std::endl;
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
