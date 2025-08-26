//
//  Array.cpp
//  2.5.3
//
//  Created by Andrew Verzino on 6/29/25.
//

#include "Array.hpp"

// ==================== Constructors & Destructor ====================

// Default constructor: creates array of 10 Points
Array::Array()
{
    m_data = new Point[10];
    m_size = 10;
}

// Constructor with size parameter
Array::Array(size_t n)
{
    m_data = new Point[n];
    m_size = n;
}

// Copy constructor: deep copy
Array::Array(const Array& source)
{
    m_size = source.m_size;
    m_data = new Point[m_size];
    for (size_t i = 0; i < m_size; i++)
    {
        m_data[i] = source.m_data[i];
    }
}

// Destructor: cleans up dynamic memory
Array::~Array()
{
    delete[] m_data;
}

// ==================== Assignment Operator ====================

// Assignment operator: deep copy with self-assignment check
Array& Array::operator = (const Array& source)
{
    if (this == &source)
    {
        return *this; // Self-assignment, do nothing
    }

    delete[] m_data; // Clean up old memory
    m_size = source.m_size;
    m_data = new Point[m_size];
    for (size_t i = 0; i < m_size; i++)
    {
        m_data[i] = source.m_data[i];
    }
    return *this;
}

// ==================== Element Access ====================

// Set the element at the given index (no-op if out of bounds)
void Array::SetElement(size_t index, const Point& element)
{
    if (index < m_size)
    {
        m_data[index] = element;
    }
}

// Get the element at the given index (by value)
// Returns first element if index is out of bounds
Point Array::GetElement(size_t index) const
{
    if (index < m_size)
    {
        return m_data[index];
    }
    return m_data[0]; // Out of bounds: return first element
}

// Index operator for non-const objects (returns reference)
// Returns reference to first element if index is out of bounds
Point& Array::operator [] (size_t index)
{
    if (index < m_size)
    {
        return m_data[index];
    }
    return m_data[0]; // Out of bounds: return reference to first element
}

// Index operator for const objects (returns const reference)
// Returns reference to first element if index is out of bounds
const Point& Array::operator [] (size_t index) const
{
    if (index < m_size)
    {
        return m_data[index];
    }
    return m_data[0]; // Out of bounds: return reference to first element
}
