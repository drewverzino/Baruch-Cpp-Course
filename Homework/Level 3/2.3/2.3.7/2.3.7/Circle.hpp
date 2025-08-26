//
//  Circle.hpp
//  2.3.7
//
//  Created by Andrew Verzino on 6/23/25.
//

#ifndef Circle_hpp
#define Circle_hpp

#define _USE_MATH_DEFINES

#include <stdio.h>
#include "Point.hpp"
#include <iostream>
#include <string>
#include <sstream>

class Circle {
private:
	Point m_centre; /* Center of circle */
	double m_radius; /* Length of circle radius */
	
public:
	/*--------------------- constructors / destructor ----------------*/
	Circle();									/* default : centre = (0,0) and radius = 1.0 */
	Circle(const Point& pt, const double r);	/* custom  : centre = (x,y) and radius = r   */
	Circle(const Circle& other);				/* copy                                      */
	~Circle();									/* destructor                                */
	
	/*--------------------- getters -------------------------*/
	Point CentrePoint() const;
	double Radius() const;
	
	/*--------------------- setters -------------------------*/
	void CentrePoint(const Point& pt) { m_centre = pt; };
	void Radius(double r) { m_radius = r; };
	
	/*--------------------- utility ----------------------------------*/
	double Diameter() const; 		/* Calculate circle diameter using radius */
	double Area() const; 			/* Calculate circle area using radius */
	double Circumference() const; 	/* Calculate circle circumference using radius */
	std::string ToString() const; 	/* "Circle (Centre = ..." */
};

/*--------------------- inline getter implementations ----------------------------------*/
inline Point Circle::CentrePoint() const { return m_centre; };
inline double Circle::Radius() const { return m_radius; };

#endif /* Circle_hpp */
