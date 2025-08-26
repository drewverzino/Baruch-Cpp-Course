//
//  Point.hpp
//  2.3.2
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
	double GetX() const {return m_x;};
	double GetY() const {return m_y;};

	/*--------------------- setters -------------------------*/
	void SetX(double x) { m_x = x; };
	void SetY(double y) { m_y = y; };

	/*--------------------- utility ----------------------------------*/
	std::string ToString() const;      /* “Point(…, …)”               */
	double DistanceOrigin() const;	   /* Calculate the distance to the origin (0, 0) */
	double Distance(const Point& p) const;	   /* Calculate the distance between two points */
};

#endif /* Point_hpp */
