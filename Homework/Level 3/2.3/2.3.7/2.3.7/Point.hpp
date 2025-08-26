//
//  Point.hpp
//  2.3.7
//
//  Created by Andrew Verzino on 6/23/25.
//

#ifndef Point_hpp
#define Point_hpp

#include <stdio.h>
#include <iostream>
#include <string>
#include <sstream>
#include <cmath>

class Point
{
private:
	double	m_x;       /* x-coordinate */
	double	m_y;       /* y-coordinate */
	
public:
	/*--------------------- constructors / destructor ----------------*/
	Point();                          /* default : (0,0) */
	Point(double x, double y);        /* custom  : (x,y) */
	Point(const Point& other);        /* copy            */
	~Point();                         /* destructor      */
	
	/*--------------------- getters -------------------------*/
	double X() const;
	double Y() const;
	
	/*--------------------- setters -------------------------*/
	void X(double x) { m_x = x; };
	void Y(double y) { m_y = y; };
	
	/*--------------------- utility ----------------------------------*/
	std::string ToString() const;      /* “Point(…, …)”               */
	double Distance() const;	   /* Calculate the distance to the origin (0, 0) */
	double Distance(const Point& p) const;	   /* Calculate the distance between two points */
};

/*--------------------- inline getter implementations ----------------------------------*/
inline double Point::X() const { return m_x; };
inline double Point::Y() const { return m_y; };

#endif /* Point_hpp */
