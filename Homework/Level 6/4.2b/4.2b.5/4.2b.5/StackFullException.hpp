//
//  StackFullException.hpp
//  4.2b.5
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef StackFullException_hpp
#define StackFullException_hpp

#include "StackException.hpp"

// Thrown when Push() is attempted on a full stack
class StackFullException : public StackException
{
public:
    StackFullException(): StackException() {} // Constructor to initialize base class
    ~StackFullException() {} // Override destructor
    std::string GetMessage() const { return "Stack is full."; }
};

#endif /* StackFullException_hpp */
