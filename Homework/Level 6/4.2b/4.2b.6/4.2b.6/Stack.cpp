//
//  Stack.cpp
//  4.2b.6
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef Stack_cpp          // avoid multiple inclusion
#define Stack_cpp

#include "Stack.hpp"
#include "StackFullException.hpp"
#include "StackEmptyException.hpp"

// ---------------- constructors / dtor / assignment ----------------

template <typename T, int size>
Stack<T, size>::Stack()
: m_data(Array<T>(size)), m_current(0) {}

template <typename T, int size>
Stack<T, size>::Stack(const Stack<T, size>& source)
: m_data(source.m_data), m_current(source.m_current) {}

template <typename T, int size>
Stack<T, size>::~Stack() = default;

template <typename T, int size>
Stack<T, size>& Stack<T, size>::operator=(const Stack<T, size>& source)
{
	if (this == &source) return *this;
	m_data    = source.m_data;
	m_current = source.m_current;
	return *this;
}

// ----------------------------- Push --------------------------------

template <typename T, int size>
void Stack<T, size>::Push(const T& element)
{
	try
	{
		m_data[m_current] = element;   // Array throws if m_current == size
		++m_current;                   // only reached on success
	}
	catch (const ArrayException&)
	{
		throw StackFullException();    // translate to stack-level error
	}
}

// ----------------------------- Pop ---------------------------------

template <typename T, int size>
T Stack<T, size>::Pop()
{
	try
	{
		int newIndex = m_current - 1;  // tentative rollback
		T elem = m_data[newIndex];     // Array throws if empty
		m_current = newIndex;          // commit on success
		return elem;
	}
	catch (const ArrayException&)
	{
		m_current = 0;                 // reset index as per exercise
		throw StackEmptyException();
	}
}
#endif /* Stack_cpp */
