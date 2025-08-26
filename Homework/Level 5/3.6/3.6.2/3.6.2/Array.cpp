//
//  Array.cpp
//  3.6.2
//
//  Created by Andrew Verzino on 7/6/25.
//

#include "Array.hpp"
#include "OutOfBoundsException.hpp"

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

// Set the element at the given index
void Array::SetElement(size_t index, const Point& element)
{
    if (index >= 0 && index < m_size)
    {
        m_data[index] = element;
        return;
    }
    throw OutOfBoundsException(index); // Pass index
}

// Get the element at the given index (by value)
Point Array::GetElement(size_t index) const
{
    if (index >= 0 && index < m_size)
    {
        return m_data[index];
    }
    throw OutOfBoundsException(index); // Pass index
}

// Index operator for non-const objects (returns reference)
Point& Array::operator [] (size_t index)
{
    if (index >= 0 && index < m_size)
    {
        return m_data[index];
    }
    throw OutOfBoundsException(index); // Pass index
}

// Index operator for const objects (returns const reference)
const Point& Array::operator [] (size_t index) const
{
    if (index >= 0 && index < m_size)
    {
        return m_data[index];
    }
    throw OutOfBoundsException(index); // Pass index
}
