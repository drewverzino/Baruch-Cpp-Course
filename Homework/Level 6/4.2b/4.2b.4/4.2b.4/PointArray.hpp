//
//  PointArray.hpp
//  4.2b.4
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef PointArray_hpp
#define PointArray_hpp

#include <stdio.h>
#include "Array.hpp"
#include "Point.hpp"

class PointArray: public Array<Point>
{
	
public:
	// Default constructor
	PointArray();

	// Constructor with size parameter
	PointArray(size_t n);

	// Copy constructor
	PointArray(const PointArray& source);

	// Destructor
	~PointArray();

	// Assignment operator
	PointArray& operator = (const PointArray& source);

    // Calculate the total length between consecutive points
    double Length() const;
};

#endif /* PointArray_hpp */
