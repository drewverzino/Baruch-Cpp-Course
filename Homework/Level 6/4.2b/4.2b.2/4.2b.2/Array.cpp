//
//  Array.cpp
//  4.2b.2
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef Array_cpp
#define Array_cpp

#include "Array.hpp"
#include "OutOfBoundsException.hpp"

// ==================== Static Member Initialization ====================
template <typename T>
size_t Array<T>::m_defaultSize = 10;

// ==================== Implementation ====================

// Default constructor: creates array of default size
template <typename T>
Array<T>::Array() : m_size(m_defaultSize), m_data(new T[m_defaultSize]) {}

// Constructor with size parameter
template <typename T>
Array<T>::Array(size_t n) : m_size(n), m_data(new T[n]) {}

// Copy constructor: deep copy
template <typename T>
Array<T>::Array(const Array<T>& source) : m_size(source.m_size), m_data(new T[source.m_size])
{
    for (size_t i = 0; i < m_size; ++i)
    {        
        m_data[i] = source.m_data[i];
    }
}

// Destructor: cleans up dynamic memory
template <typename T>
Array<T>::~Array()
{
    delete[] m_data;
}

// ==================== Assignment Operator ====================

template <typename T>
Array<T>& Array<T>::operator = (const Array<T>& source)
{
    if (this == &source) return *this;
    delete[] m_data;
    m_size = source.m_size;
    m_data = new T[m_size];
    for (size_t i = 0; i < m_size; ++i)
    {
        m_data[i] = source.m_data[i];
    }
    return *this;
}

// ==================== Element Access ====================

template <typename T>
void Array<T>::SetElement(size_t index, const T& element)
{
    if (index < m_size && index >= 0)
    {
        m_data[index] = element;
    }
    else
    {
        throw OutOfBoundsException(index);
    }
}

template <typename T>
T Array<T>::GetElement(size_t index) const
{
    if (index < m_size && index >= 0)
    {
        return m_data[index];
    }
    else
    {
        throw OutOfBoundsException(index);
    }
}

template <typename T>
T& Array<T>::operator [] (size_t index)
{
    if (index < m_size && index >= 0)
    {
        return m_data[index];
    }
    else
    {
        throw OutOfBoundsException(index);
    }
}

template <typename T>
const T& Array<T>::operator [] (size_t index) const
{
    if (index < m_size && index >= 0)
    {
        return m_data[index];
    }
    else
    {
        throw OutOfBoundsException(index);
    }
}

#endif /* Array_cpp */
