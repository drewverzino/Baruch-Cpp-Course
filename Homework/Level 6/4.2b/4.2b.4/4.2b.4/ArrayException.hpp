//
//  ArrayException.hpp
//  4.2b.4
//
//  Created by Andrew Verzino on 7/10/25.
//


#ifndef ArrayException_hpp
#define ArrayException_hpp

#include <stdio.h>
#include <iostream>
#include <string>

class ArrayException
{
	
public:
	ArrayException(); // Default constructor
	virtual ~ArrayException(); // Destructor
	
	virtual std::string GetMessage() const = 0;
};

#endif /* ArrayException_hpp */
