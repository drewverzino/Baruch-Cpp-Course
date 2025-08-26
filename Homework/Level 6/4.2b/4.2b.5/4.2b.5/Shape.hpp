//
//  Shape.hpp
//  4.2b.5
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef Shape_hpp
#define Shape_hpp

#include <string>

class Shape 
{
private:
    int m_id;

public:
    /*--------------------- Constructors / Destructor ----------------*/
    Shape(); // Default constructor
    Shape(const Shape& other); // Copy constructor
    virtual ~Shape(); // Destructor

    /*--------------------- Operator Overloading ---------------------*/
    Shape& operator = (const Shape& source);  // Assignment operator

    /*--------------------- Utility ---------------------------------*/
    virtual std::string ToString() const; // Returns a string representation of the shape
    int ID() const { return m_id; } // Getter for id
    virtual void Draw() = 0; // Pure virtual function for drawing the shape
    void Print() const; // Prints the shape's ID and calls Draw
};

#endif /* Shape_hpp */
