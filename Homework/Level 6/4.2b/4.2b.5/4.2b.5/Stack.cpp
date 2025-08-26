//
//  Stack.cpp
//  4.2b.5
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef Stack_cpp          // avoid multiple inclusion
#define Stack_cpp

#include "Stack.hpp"
#include "StackFullException.hpp"
#include "StackEmptyException.hpp"

// --------------------- constructors / dtor / assignment ---------------------

template <typename T>
Stack<T>::Stack() : m_data(Array<T>()), m_current(0) {}

template <typename T>
Stack<T>::Stack(size_t size) : m_data(Array<T>(size)), m_current(0) {}

template <typename T>
Stack<T>::Stack(const Stack<T>& source)
    : m_data(source.m_data), m_current(source.m_current) {}

template <typename T>
Stack<T>::~Stack() = default;

template <typename T>
Stack<T>& Stack<T>::operator=(const Stack<T>& source)
{
    if (this == &source) return *this;       // self-assignment guard
    m_data    = source.m_data;               // deep copy
    m_current = source.m_current;
    return *this;
}

//--------------------------- Push ----------------------------------

template <typename T>
void Stack<T>::Push(const T& element)
{
    try
    {
        m_data[m_current] = element;   // Array may throw if full
        ++m_current;                   // advance only on success
    }
    catch (const ArrayException&)
    {
        // Leave m_current unchanged; translate to stack-specific error
        throw StackFullException();
    }
}

//--------------------------- Pop -----------------------------------

template <typename T>
T Stack<T>::Pop()
{
    try
    {
        size_t newIndex = m_current - 1;  // tentative rollback
        T elem = m_data[newIndex];        // Array may throw if empty
        m_current = newIndex;             // commit only on success
        return elem;
    }
    catch (const ArrayException&)
    {
        m_current = 0;                    // reset index as per exercise
        throw StackEmptyException();
    }
}

#endif /* Stack_cpp */