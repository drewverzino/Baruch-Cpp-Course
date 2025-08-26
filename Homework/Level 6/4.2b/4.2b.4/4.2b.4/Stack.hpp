//
//  Stack.hpp
//  4.2b.4
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef Stack_hpp
#define Stack_hpp

#include <stdio.h>
#include "Array.hpp"

template <typename T>
class Stack
{
private:
	Array<T> m_data; 	// Array to hold stack elements
	size_t m_current;	// Index of the top element in the stack
	
public:
	Stack();                           // default capacity
	Stack(size_t size);       // user-supplied capacity
	Stack(const Stack& source);        // copy
	~Stack();                          // destructor
	Stack& operator=(const Stack& source);   // assignment

	void Push(const T& element);       // add element (may throw if full)
	T Pop();                        // remove & return top element
};

#ifndef Stack_cpp
#include "Stack.cpp"
#endif /* Stack_cpp */

#endif /* Stack_hpp */
