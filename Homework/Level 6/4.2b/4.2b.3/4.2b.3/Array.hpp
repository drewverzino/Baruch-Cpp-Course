//
//  Array.hpp
//  4.2b.3
//
//  Created by Andrew Verzino on 7/10/25.
//


#ifndef Array_hpp
#define Array_hpp

#include <cstddef>
#include "OutOfBoundsException.hpp"

// Array class for managing a dynamic array of Point objects.
// Provides constructors, destructor, element access, and assignment operations.
template <typename T>
class Array
{
private:
    static size_t m_defaultSize; // Default size of the array if not specified
    size_t m_size;      // Number of elements in the array
    T* m_data;      // Pointer to the dynamic array of Points

public:
    // Default constructor
    Array();

    // Constructor with size parameter
    explicit Array(size_t n);

    // Copy constructor
    Array(const Array<T>& source);

    // Destructor
    ~Array();

    // Returns the size of the array
    size_t Size() const { return m_size; }

    // Sets the element at the given index
    void SetElement(size_t index, const T& element);

    // Gets the element at the given index (by value)
    T GetElement(size_t index) const;

    // Assignment operator
    Array<T>& operator = (const Array<T>& source);

    // Index operator for non-const objects (returns reference)
    T& operator [] (size_t index);

    // Index operator for const objects (returns const reference)
    const T& operator [] (size_t index) const;

    static size_t DefaultSize() { return m_defaultSize; }
    static void DefaultSize(size_t size) { m_defaultSize = size; }
};

#ifndef Array_cpp
#include "Array.cpp"
#endif

#endif /* Array_hpp */
