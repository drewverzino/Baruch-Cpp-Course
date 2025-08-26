//
//  StackException.hpp
//  4.2b.5
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef StackException_hpp
#define StackException_hpp

#include <string>

// Abstract base class for all stack-related exceptions
class StackException
{
public:
    StackException() {};                  
    virtual std::string GetMessage() const = 0;   // pure virtual
    virtual ~StackException() {}                  // virtual destructor
};

#endif /* StackException_hpp */