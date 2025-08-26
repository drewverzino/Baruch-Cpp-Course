//
//  OutOfBoundsException.cpp
//  4.2b.5
//
//  Created by Andrew Verzino on 7/10/25.
//

#include "OutOfBoundsException.hpp"

/*---------------- Default constructor -------------------------------*/
OutOfBoundsException::OutOfBoundsException() : ArrayException(), m_index(-1)
{
    // Default constructor
}

/*---------------- Custom constructor --------------------------------*/
OutOfBoundsException::OutOfBoundsException(int index) : ArrayException(), m_index(index)
{
    // Custom constructor with index
}

/*---------------- Destructor ----------------------------------------*/
OutOfBoundsException::~OutOfBoundsException()
{
    // Destructor
}

/*---------------- GetMessage ----------------------------------------*/
// Returns a message indicating the index that caused the exception.
std::string OutOfBoundsException::GetMessage() const
{
    return "Index out of bounds: " + std::to_string(m_index);
}
