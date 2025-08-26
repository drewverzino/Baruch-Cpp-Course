//
//  Stack.cpp
//  4.2b.4
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef Stack_cpp          // avoid multiple inclusion
#define Stack_cpp

#include "Stack.hpp"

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
    if (this == &source) return *this;      // self-assignment check
    m_data    = source.m_data;              // deep-copy array
    m_current = source.m_current;
    return *this;
}

// ------------------------------ Push ----------------------------------------

template <typename T>
void Stack<T>::Push(const T& element)
{
    // Write first—if Array throws (stack full), m_current stays unchanged.
    m_data[m_current] = element;   // Array's operator[] may throw
    ++m_current;                   // advance only after a successful write
}

// ------------------------------ Pop -----------------------------------------

template <typename T>
T Stack<T>::Pop()
{
    // No explicit empty check—let Array throw if m_current == 0.
    size_t newIndex = m_current - 1;  // copy first; m_current unchanged yet
    T elem = m_data[newIndex];        // may throw (out of bounds)
    m_current = newIndex;             // commit only after successful read
    return elem;
}

#endif /* Stack_cpp */