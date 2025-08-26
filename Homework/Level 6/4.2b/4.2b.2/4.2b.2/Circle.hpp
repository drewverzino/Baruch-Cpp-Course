//
//  Circle.hpp
//  4.2b.2
//
//  Created by Andrew Verzino on 7/10/25.
//


#ifndef Circle_hpp
#define Circle_hpp

#define _USE_MATH_DEFINES

#include <stdio.h>
#include "Point.hpp"
#include <iostream>
#include <string>
#include <sstream>

using std::ostream;

class Circle: public Shape
{
private:
    Point m_centre;   // Center of circle
    double m_radius;  // Length of circle radius

public:
    /*--------------------- Constructors / Destructor ----------------*/
    Circle();                                   // Default: centre = (0,0), radius = 1.0
    Circle(const Point& pt, const double r);     // Custom: centre = (x,y), radius = r
    Circle(const Circle& other);                 // Copy constructor
    ~Circle();                                  // Destructor

    /*--------------------- Operator Overloading ---------------------*/
    Circle& operator = (const Circle& source);   // Assignment operator

    /*--------------------- Getters ---------------------------------*/
    Point CentrePoint() const;                   // Get center point
    double Radius() const;                       // Get radius

    /*--------------------- Setters ---------------------------------*/
    void CentrePoint(const Point& pt) { m_centre = pt; }
    void Radius(double r) { m_radius = r; }

    /*--------------------- Utility ---------------------------------*/
    double Diameter() const;                     // Calculate diameter
    double Area() const;                         // Calculate area
    double Circumference() const;                // Calculate circumference
    std::string ToString() const;                // String representation
    void Draw();                          // Draw the circle
};

/*--------------------- Inline Getter Implementations ---------------*/
inline Point Circle::CentrePoint() const { return m_centre; }
inline double Circle::Radius() const { return m_radius; }

/*--------------------- Stream Insertion Operator -------------------*/
ostream& operator << (ostream& os, const Circle& c);   // Send to ostream

#endif /* Circle_hpp */
