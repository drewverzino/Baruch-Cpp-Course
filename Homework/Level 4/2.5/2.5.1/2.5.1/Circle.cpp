//
//  Circle.cpp
//  2.5.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#include "Circle.hpp"

/*---------------- Default constructor -------------------------------*/
Circle::Circle()
{
    m_centre = Point();
    m_radius = 1.0;
}

/*---------------- Custom constructor --------------------------------*/
Circle::Circle(const Point& pt, const double r)
{
    m_centre = pt;
    m_radius = r;
}

/*---------------- Copy constructor ----------------------------------*/
Circle::Circle(const Circle& other)
{
    m_centre = Point(other.CentrePoint().X(), other.CentrePoint().Y());
    m_radius = other.Radius();
}

/*---------------- Destructor ----------------------------------------*/
Circle::~Circle()
{
    
}

/*---------------- Diameter ------------------------------------------*/
double Circle::Diameter() const
{
    return 2.0 * m_radius;
}

/*---------------- Area ----------------------------------------------*/
double Circle::Area() const
{
    return m_radius * m_radius * M_PI;
}

/*---------------- Circumference -------------------------------------*/
double Circle::Circumference() const
{
    return M_PI * 2.0 * m_radius;
}

/*---------------- ToString ------------------------------------------*/
std::string Circle::ToString() const
{
    std::ostringstream oss;
    oss << "Circle (Centre = " << m_centre.ToString()
        << ", r= " << m_radius << ")";
    return oss.str();
}

/*---------------- Assignment operator -------------------------------*/
/**
 * Assigns the center point and radius of another Circle to this Circle.
 * @param source The source Circle to copy from.
 * @return Reference to this Circle.
 */
Circle& Circle::operator = (const Circle& source)
{
    (*this).m_centre = source.m_centre;
    (*this).m_radius = source.m_radius;
    return *this;
}

/*---------------- Stream insertion operator -------------------------*/
ostream& operator << (ostream& os, const Circle& c)
{
    os << c.ToString();
    return os;
}
