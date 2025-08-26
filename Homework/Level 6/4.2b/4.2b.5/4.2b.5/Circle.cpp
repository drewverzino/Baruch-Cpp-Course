//
//  Circle.cpp
//  4.2b.5
//
//  Created by Andrew Verzino on 7/10/25.
//


#include "Circle.hpp"

/*---------------- Default constructor -------------------------------*/
Circle::Circle() : Shape(), m_centre(Point()), m_radius(1.0)
{
    /* Default constructor initializes center to (0,0) and radius to 1.0 */
    std::cout << "Calling Circle default constructor." << std::endl;
}

/*---------------- Custom constructor --------------------------------*/
Circle::Circle(const Point& pt, const double r) : Shape(), m_centre(pt), m_radius(r)
{
    /* Custom constructor initializes center to (x,y) and radius to r */
    std::cout << "Calling Circle custom constructor." << std::endl;
}

/*---------------- Copy constructor ----------------------------------*/
Circle::Circle(const Circle& other) : Shape(other), m_centre(other.CentrePoint()), m_radius(other.Radius())
{
    /* Copy constructor initializes center and radius from another Circle */
    std::cout << "Calling Circle copy constructor." << std::endl;
}

/*---------------- Destructor ----------------------------------------*/
Circle::~Circle()
{
    std::cout << "Calling Circle destructor." << std::endl;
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
    std::string s = Shape::ToString();
    oss << "Circle (Centre = " << m_centre.ToString()
        << ", r= " << m_radius << ")"
        << " " << s;
    return oss.str();
}

/*---------------- Assignment operator -------------------------------*/
Circle& Circle::operator = (const Circle& source)
{
    if (this == &source) return *this;
    Shape::operator=(source); // Call base assignment
    m_centre = source.m_centre;
    m_radius = source.m_radius;
    return *this;
}

/*---------------- Stream insertion operator -------------------------*/
ostream& operator << (ostream& os, const Circle& c)
{
    os << c.ToString();
    return os;
}

/*---------------- Draw function -------------------------------------*/
void Circle::Draw()
{
    std::cout << "Drawing Circle with center at " << m_centre.ToString()
              << " and radius " << m_radius << std::endl;
}
