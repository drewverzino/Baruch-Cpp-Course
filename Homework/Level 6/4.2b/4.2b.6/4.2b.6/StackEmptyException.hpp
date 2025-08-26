//
//  StackEmptyException.hpp
//  4.2b.6
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef StackEmptyException_hpp
#define StackEmptyException_hpp

#include "StackException.hpp"

// Thrown when Pop() is attempted on an empty stack
class StackEmptyException : public StackException
{
public:
    StackEmptyException() : StackException() {} // Constructor to initialize base class
    ~StackEmptyException() {} // Override destructor
    std::string GetMessage() const { return "Stack is empty."; }
};

#endif /* StackEmptyException_hpp */
