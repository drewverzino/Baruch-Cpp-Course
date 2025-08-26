//
//  Line.cpp
//  4.2b.6
//
//  Created by Andrew Verzino on 7/10/25.
//


#include "Line.hpp"

/*---------------- Default constructor -------------------------------*/
Line::Line() : Shape(), m_p1(Point()), m_p2(Point())
{
    std::cout << "Calling Line default constructor." << std::endl;
}

/*---------------- Custom constructor --------------------------------*/
Line::Line(const Point& p1, const Point& p2) : Shape(), m_p1(p1), m_p2(p2)
{
    std::cout << "Calling Line custom constructor." << std::endl;
}


/*---------------- Copy constructor ----------------------------------*/
Line::Line(const Line& other) : Shape(other), m_p1(other.P1()), m_p2(other.P2())
{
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
    std::string s = Shape::ToString();
    oss << "Line: " << m_p1.ToString()
        << " ------ " << m_p2.ToString()
        << " " << s;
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
    if (this == &source) return *this;
    Shape::operator=(source); // Call base assignment
    m_p1 = source.m_p1;
    m_p2 = source.m_p2;
    return *this;
}

/*---------------- Stream insertion operator -------------------------*/
// Outputs the string representation of the Line to the output stream.
std::ostream& operator<<(std::ostream& os, const Line& l)
{
    return os << "Line: " << l.m_p1 << " —— " << l.m_p2;
}

/*---------------- Draw function -------------------------------------*/
void Line::Draw()
{
    std::cout << "Drawing Line from " << m_p1.ToString() << " to " << m_p2.ToString() << std::endl;
}
