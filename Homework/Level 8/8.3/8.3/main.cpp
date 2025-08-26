//
//  main.cpp
//  8.3
//
//  Created by Andrew Verzino on 7/18/25.
//

#include <iostream>
#include <boost/variant.hpp>
#include "Point.hpp"
#include "Line.hpp"
#include "Circle.hpp"
#include "MoveVisitor.hpp"
#include "PrintVisitor.hpp"

// Typedef for a variant that can hold Point, Line, or Circle
typedef boost::variant<Point, Line, Circle> ShapeType;

// Function to create a shape based on user input and return as a variant
ShapeType CreateShape()
{
    int choice;
    std::cout << "Choose shape (1=Point, 2=Line, 3=Circle): ";
    std::cin >> choice;

    switch (choice)
    {
        case 1:
            // Create and return a Point
            return Point(1.0, 2.0);
        case 2:
            // Create and return a Line
            return Line(Point(1.0, 2.0), Point(3.0, 4.0));
        case 3:
            // Create and return a Circle
            return Circle(Point(1.0, 2.0), 5.0);
        default:
            std::cout << "Invalid choice, defaulting to Point.\n";
            return Point();
    }
}

int main()
{
    // Create a shape variant based on user input
    ShapeType shape = CreateShape();

    // Print the shape using PrintVisitor
    boost::apply_visitor(PrintVisitor(), shape);

    // Try to extract a Line from the variant and handle exception
    try
    {
        Line l = boost::get<Line>(shape);
        std::cout << "Extracted Line: " << l << std::endl;
    }
    catch (const boost::bad_get& e)
    {
        std::cout << "Variant does not contain a Line." << std::endl;
    }

    // Move the shape by (2, 3) using MoveVisitor
    MoveVisitor mover(2.0, 3.0);
    boost::apply_visitor(mover, shape);

    // Print the moved shape
    std::cout << "After moving:" << std::endl;
    boost::apply_visitor(PrintVisitor(), shape);

    return 0;
}
