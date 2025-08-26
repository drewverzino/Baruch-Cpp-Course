//
//  Point.cpp
//  4.2b.5
//
//  Created by Andrew Verzino on 7/10/25.
//

#include "Point.hpp"

/*---------------- Default constructor -------------------------------*/
Point::Point() : Shape(), m_x(0), m_y(0)
{
    std::cout << "Calling Point default constructor." << std::endl;
}

/*---------------- Custom constructor --------------------------------*/
Point::Point(double x, double y) : Shape(), m_x(x), m_y(y)
{
    std::cout << "Calling Point custom constructor." << std::endl;
}

/*---------------- Copy constructor ----------------------------------*/
Point::Point(const Point& other) : Shape(other), m_x(other.X()), m_y(other.Y())
{
    std::cout << "Calling Point copy constructor." << std::endl;
}

/*---------------- Single value constructor --------------------------*/
Point::Point(double x) : Shape(), m_x(x), m_y(x)
{
    std::cout << "Calling Point single value constructor." << std::endl;
}

/*---------------- Destructor ----------------------------------------*/
Point::~Point()
{
    std::cout << "Calling Point destructor." << std::endl;
}

/*---------------- ToString ------------------------------------------*/
std::string Point::ToString() const
{
    std::ostringstream oss;
    std::string s = Shape::ToString();
    oss << "Point (" << m_x << ", " << m_y << ")" << " " << s;
    return oss.str();
}

/*---------------- Distance to origin --------------------------------*/
double Point::Distance() const
{
    double squared_sum = m_x * m_x + m_y * m_y;
    return std::sqrt(squared_sum);
}

/*---------------- Distance to another point -------------------------*/
double Point::Distance(const Point& p) const
{
    double dx = m_x - p.X();
    double dy = m_y - p.Y();
    return std::sqrt(dx * dx + dy * dy);
}

/*---------------- Negation operator ---------------------------------*/
// Returns a new Point with both coordinates negated.
Point Point::operator - () const
{
    return Point(-(*this).m_x, -(*this).m_y);
}

/*---------------- Scalar multiplication operator --------------------*/
// Returns a new Point scaled by the given factor.
Point Point::operator * (double factor) const
{
    double x = (*this).m_x * factor;
    double y = (*this).m_y * factor;
    return Point(x, y);
}

/*---------------- Addition operator ---------------------------------*/
// Returns a new Point that is the sum of this Point and another Point.
Point Point::operator + (const Point& p) const
{
    double x = (*this).m_x + p.m_x;
    double y = (*this).m_y + p.m_y;
    return Point(x, y);
}

/*---------------- Equality operator ---------------------------------*/
// Returns true if both Points have the same coordinates.
bool Point::operator == (const Point& p) const
{
    return (*this).m_x == p.m_x && (*this).m_y == p.m_y;
}

/*---------------- Assignment operator -------------------------------*/
// Assigns the coordinates of another Point to this Point.
Point& Point::operator = (const Point& source)
{
    if (this == &source) return *this;
    Shape::operator=(source); // Call base assignment
    m_x = source.m_x;
    m_y = source.m_y;
    return *this;
}

/*---------------- Compound assignment operator ----------------------*/
// Scales this Point by the given factor and assigns the result to itself.
Point& Point::operator *= (double factor)
{
    (*this).m_x *= factor;
    (*this).m_y *= factor;
    return *this;
}

/*---------------- Global scalar multiplication operator -------------*/
// Returns a new Point scaled by the given factor (factor * Point).
Point operator * (double factor, const Point& p)
{
    return Point(p.X() * factor, p.Y() * factor);
}

//---------------- Output stream operator -----------------------------
// Allows a Point to be sent to an output stream (e.g., std::cout).
std::ostream& operator<<(std::ostream& os, const Point& p)
{
    return os << "Point(" << p.m_x << ", " << p.m_y << ")";
}

/*---------------- Draw function -------------------------------------*/
void Point::Draw()
{
    std::cout << "Drawing Point at (" << m_x << ", " << m_y << ")" << std::endl;
}
