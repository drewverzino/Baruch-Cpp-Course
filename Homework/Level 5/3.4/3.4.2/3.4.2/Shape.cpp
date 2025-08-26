//
//  Shape.hpp
//  3.4.2
//
//  Created by Andrew Verzino on 7/2/25.
//

#include <stdlib.h>
#include <iostream>
#include "Shape.hpp"

Shape::Shape() : m_id(std::rand()) {
    // Default constructor initializes m_id to 0
    std::cout << "Calling Shape default constructor." << std::endl;
}

Shape::Shape(const Shape& other) : m_id(other.m_id)
{
    std::cout << "Calling Shape copy constructor." << std::endl;
}

Shape::~Shape()
{
    std::cout << "Calling Shape destructor." << std::endl;
}

Shape& Shape::operator = (const Shape& source)
{
    if (this == &source) return *this;
    m_id = source.m_id;
    std::cout << "Calling Shape assignment operator." << std::endl;
    return *this;
}

std::string Shape::ToString() const
{
    return "ID: " + std::to_string(m_id);
}
