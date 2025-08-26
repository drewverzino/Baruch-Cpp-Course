//
//  main.cpp
//  8.1
//
//  Created by Andrew Verzino on 7/18/25.
//

#include <iostream>
#include <boost/shared_ptr.hpp>
#include "Array.hpp"
#include "Shape.hpp"
#include "Point.hpp"
#include "Line.hpp"
#include "Circle.hpp"

// Typedef for a shared pointer to Shape
typedef boost::shared_ptr<Shape> ShapePtr;

// Typedef for an array of shared pointers to Shape
typedef Array<ShapePtr> ShapeArray;

int main()
{
    // Create an array of shared pointers to shapes
    ShapeArray arr(3);

    // Fill the array with different shapes using shared pointers
    arr[0] = ShapePtr(new Point(1.0, 2.0));
    arr[1] = ShapePtr(new Line(Point(1.0, 2.0), Point(3.0, 4.0)));
    arr[2] = ShapePtr(new Circle(Point(1.0, 2.0), 5.0));

    // Print each shape in the array
    for (int i = 0; i < arr.Size(); ++i)
    {
        std::cout << arr[i]->ToString() << std::endl;
    }
    // No need to manually delete shapes; shared_ptr handles cleanup
    return 0;
}
