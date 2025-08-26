//
//  Shape.hpp
//  3.4.2
//
//  Created by Andrew Verzino on 7/2/25.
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
    Shape();
    Shape(const Shape& other);
    ~Shape();

    /*--------------------- Operator Overloading ---------------------*/
    Shape& operator = (const Shape& source);  // Assignment operator

    /*--------------------- Utility ---------------------------------*/
    virtual std::string ToString() const;
    int ID() const { return m_id; } // Getter for id
};

#endif /* Shape_hpp */
