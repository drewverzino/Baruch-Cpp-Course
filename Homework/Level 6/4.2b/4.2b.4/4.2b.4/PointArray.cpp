//
//  PointArray.cpp
//  4.2b.4
//
//  Created by Andrew Verzino on 7/10/25.
//

#include "PointArray.hpp"

// Default constructor
PointArray::PointArray() : Array<Point>() {}

// Constructor with size parameter
PointArray::PointArray(size_t n) : Array<Point>(n) {}

// Copy constructor
PointArray::PointArray(const PointArray& source) : Array<Point>(source) {}

// Destructor
PointArray::~PointArray() 
{
    // No special cleanup needed, handled by Array<Point>
}

// Assignment operator
PointArray& PointArray::operator = (const PointArray& source)
{
    if (this == &source) return *this;
    Array<Point>::operator=(source); // Call base assignment operator
    return *this;
}

// Total of all pair-wise distances in the array
double PointArray::Length() const
{
    double totalLength = 0.0;
    std::size_t n = Size();               // inherited from Array
    if (n < 2) return totalLength;        // nothing to sum

    for (std::size_t i = 0; i + 1 < n; ++i)
    {
        const Point& pi = GetElement(i);  // grab once per outer loop
        for (std::size_t j = i + 1; j < n; ++j)
        {
            totalLength += pi.Distance(GetElement(j));
        }
    }
    return totalLength;
}
