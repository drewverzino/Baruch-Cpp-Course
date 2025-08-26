//
//  Shape.hpp
//  3.5.1
//
//  Created by Andrew Verzino on 7/3/25.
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
    ~Shape(); // Destructor

    /*--------------------- Operator Overloading ---------------------*/
    Shape& operator = (const Shape& source);  // Assignment operator

    /*--------------------- Utility ---------------------------------*/
    virtual std::string ToString() const;
    int ID() const { return m_id; } // Getter for id
};

#endif /* Shape_hpp */
