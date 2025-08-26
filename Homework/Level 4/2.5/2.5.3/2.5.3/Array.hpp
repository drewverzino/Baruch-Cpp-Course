//
//  Array.hpp
//  2.5.3
//
//  Created by Andrew Verzino on 6/29/25.
//

#ifndef Array_hpp
#define Array_hpp

#include <stdio.h>
#include "Point.hpp"

// Array class for managing a dynamic array of Point objects.
// Provides constructors, destructor, element access, and assignment operations.
class Array
{
private:
    size_t m_size;      // Number of elements in the array
    Point* m_data;      // Pointer to the dynamic array of Points

public:
    // Default constructor
    Array();

    // Constructor with size parameter
    explicit Array(size_t n);

    // Copy constructor
    Array(const Array& source);

    // Destructor
    ~Array();

    // Returns the size of the array
    size_t Size() const { return m_size; }

    // Sets the element at the given index
    void SetElement(size_t index, const Point& element);

    // Gets the element at the given index (by value)
    Point GetElement(size_t index) const;

    // Assignment operator
    Array& operator = (const Array& source);

    // Index operator for non-const objects (returns reference)
    Point& operator [] (size_t index);

    // Index operator for const objects (returns const reference)
    const Point& operator [] (size_t index) const;
};

#endif /* Array_hpp */
