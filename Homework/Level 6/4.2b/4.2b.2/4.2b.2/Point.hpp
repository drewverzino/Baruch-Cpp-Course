//
//  Point.hpp
//  4.2b.2
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef Point_hpp
#define Point_hpp

#include <stdio.h>
#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include "Shape.hpp"
using std::ostream;

class Point: public Shape
{
private:
    double	m_x;       // x-coordinate
    double	m_y;       // y-coordinate
    
public:
    /*--------------------- Constructors / Destructor ----------------*/
    Point();                          // Default: (0,0)
    Point(double x, double y);        // Custom: (x,y)
    Point(const Point& other);        // Copy constructor
    explicit Point(double x);         // Single value constructor (x, x)
    ~Point();                         // Destructor
    
    /*--------------------- Operator Overloading ---------------------*/
    Point operator - () const;                // Negate the coordinates
    Point operator * (double factor) const;   // Scale the coordinates
    Point operator + (const Point& p) const;  // Add coordinates
    bool operator == (const Point& p) const;  // Equality comparison
    Point& operator = (const Point& source);  // Assignment operator
    Point& operator *= (double factor);       // Scale and assign

    /*--------------------- Getters ---------------------------------*/
    double X() const;
    double Y() const;
    
    /*--------------------- Setters ---------------------------------*/
    void X(double x) { m_x = x; }
    void Y(double y) { m_y = y; }
    
    /*--------------------- Utility ---------------------------------*/
    std::string ToString() const;             // String representation
    double Distance() const;                  // Distance to origin (0,0)
    double Distance(const Point& p) const;    // Distance between two points
    void Draw();                          // Draw the point

    /*--------------------- Stream Insertion Operator ---------------*/
    friend ostream& operator << (ostream& os, const Point& p);        // Send to ostream
    
};

/*--------------------- Inline Getter Implementations ---------------*/
inline double Point::X() const { return m_x; }
inline double Point::Y() const { return m_y; }

Point operator * (double factor, const Point& p);          // Scale coordinates (factor * Point)

#endif /* Point_hpp */
