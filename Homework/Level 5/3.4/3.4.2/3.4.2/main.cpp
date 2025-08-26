//
//  main.cpp
//  3.4.2
//
//  Created by Andrew Verzino on 7/2/25.
//

#include <iostream>
#include "Shape.hpp"
#include "Point.hpp"
#include "Line.hpp"
using namespace std;

int main()
{
    Shape s; // Create shape.
    Point p(10, 20); // Create point.
    Line l(Point(1, 2), Point(3, 4)); // Create line.

    cout << s.ToString() << endl; // Print shape.
    cout << p.ToString() << endl; // Print point.
    cout << l.ToString() << endl; // Print line.

    cout << "Shape ID: " << s.ID() << endl; // ID of the shape.
    cout << "Point ID: " << p.ID() << endl; // ID of the point. Does this work?
    /* Yes, this works because Point inherits from Shape and thus has an ID() function. */

    cout << "Line ID: " << l.ID() << endl; // ID of the line. Does this work?
    /* Yes, this works for the same reason as above. */

    Shape* sp; // Create pointer to a shape variable.
    sp = &p; // Point in a shape variable. Possible?
    /*  Yes, this is possible because Point is derived from Shape (polymorphism). */

    cout << sp->ToString() << endl; // What is printed?
    /* If ToString() is not virtual in Shape, Shape's ToString() is called (prints only the ID).
    If ToString() is virtual and overridden in Point, Point's ToString() is called (prints point info and ID). */

    // Create and copy Point p to new point.
    Point p2;
    p2 = p;
    cout << p2 << ", " << p2.ID() << endl; // Is the ID copied if you do not call
                                           // the base class assignment in point?
    /* No, the ID is NOT copied if you do not call the base class assignment operator in Point.
    Only the Point data members are copied, not the Shape (ID) part.
	Always call Shape::operator= in Point's assignment operator to copy the ID. */

    return 0;
}
