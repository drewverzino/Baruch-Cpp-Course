//
//  Line.hpp
//  4.2b.3
//
//  Created by Andrew Verzino on 7/10/25.
//


#ifndef Line_hpp
#define Line_hpp

#include <stdio.h>
#include <string>
#include <iostream>
#include <sstream>
#include "Point.hpp"
#include "Shape.hpp"
using std::ostream;

class Line: public Shape
{
private:
    Point m_p1;   // Start point
    Point m_p2;   // End point

public:
    /*--------------------- Constructors / Destructor ----------------*/
    Line();                                      // Default: (0,0) and (0,0)
    Line(const Point& p1, const Point& p2);      // Custom: (x1,y1) and (x2,y2)
    Line(const Line& other);                     // Copy constructor
    ~Line();                                     // Destructor

    /*--------------------- Operator Overloading ---------------------*/
    Line& operator = (const Line& source);       // Assignment operator

    /*--------------------- Getters ---------------------------------*/
    Point P1() const;                            // Get start point
    Point P2() const;                            // Get end point

    /*--------------------- Setters ---------------------------------*/
    void P1(const Point& other) { m_p1 = other; }
    void P2(const Point& other) { m_p2 = other; }

    /*--------------------- Utility ---------------------------------*/
    std::string ToString() const;                // String representation
    double Length() const;                       // Calculate the length of the line
    void Draw();                          // Draw the line

    /*--------------------- Stream Insertion Operator -------------------*/
    friend ostream& operator << (ostream& os, const Line& l); // Send to ostream.
};

/*--------------------- Inline Getter Implementations ---------------*/
inline Point Line::P1() const { return m_p1; }
inline Point Line::P2() const { return m_p2; }

#endif /* Line_hpp */
