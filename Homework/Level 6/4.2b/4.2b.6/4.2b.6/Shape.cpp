//
//  Shape.hpp
//  4.2b.6
//
//  Created by Andrew Verzino on 7/10/25.
//

#include <stdlib.h>
#include <iostream>
#include "Shape.hpp"

/*---------------- Default constructor -------------------------------*/
Shape::Shape() : m_id(std::rand()) {
    // Default constructor initializes m_id to rand
    std::cout << "Calling Shape default constructor." << std::endl;
}

/*---------------- Custom constructor --------------------------------*/
Shape::Shape(const Shape& other) : m_id(other.m_id)
{
    std::cout << "Calling Shape copy constructor." << std::endl;
}

/*---------------- Destructor ----------------------------------------*/
Shape::~Shape()
{
    std::cout << "Calling Shape destructor." << std::endl;
}

/*---------------- Assignment operator -------------------------------*/
// Assigns the ID of another Shape to this Shape.
Shape& Shape::operator = (const Shape& source)
{
    if (this == &source) return *this;
    m_id = source.m_id;
    std::cout << "Calling Shape assignment operator." << std::endl;
    return *this;
}

/*---------------- ToString ------------------------------------------*/
// Returns a string representation of the shape.
std::string Shape::ToString() const
{
    return "ID: " + std::to_string(m_id);
}

/*---------------- Draw -----------------------------------------------*/
// Prints the shape's ID and calls Draw.
void Shape::Print() const
{
    std::cout << this->ToString() << std::endl;
}
