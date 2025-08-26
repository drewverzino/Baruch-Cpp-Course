//
//  OutOfBoundsException.hpp
//  3.6.2
//
//  Created by Andrew Verzino on 7/6/25.
//

#ifndef OutOfBoundsException_hpp
#define OutOfBoundsException_hpp

#include <stdio.h>
#include "ArrayException.hpp"

class OutOfBoundsException: public ArrayException
{
private:
    int m_index;  // Index that caused the exception
public:
    /*--------------------- Constructors / Destructor ----------------*/
    OutOfBoundsException();            // Default constructor
    OutOfBoundsException(int index);  // Custom constructor with index
    ~OutOfBoundsException();           // Destructor

    /*--------------------- Getters ---------------------------------*/
    std::string GetMessage() const;   
};

#endif /* OutOfBoundsException_hpp */
