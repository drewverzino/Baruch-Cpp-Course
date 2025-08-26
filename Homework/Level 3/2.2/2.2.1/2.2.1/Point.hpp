//
//  Point.hpp
//  2.2.1
//
//  Created by Andrew Verzino on 6/23/25.
//

#ifndef Point_hpp
#define Point_hpp

#include <stdio.h>
#include <string>
#include <sstream>

class Point
{
private:
	double	m_x;       /* x-coordinate */
	double	m_y;       /* y-coordinate */
	
public:
	/*--------------------- constructors / destructor ----------------*/
	Point();	/* default (0,0)               */
	~Point(); 	/* destructor                  */

	/*--------------------- getters -------------------------*/
	double GetX() const {return m_x;};
	double GetY() const {return m_y;};

	/*--------------------- setters -------------------------*/
	void SetX(double x) { m_x = x; };
	void SetY(double y) { m_y = y; };

	/*--------------------- utility ----------------------------------*/
	std::string ToString() const;      /* “Point(…, …)”               */
};

#endif /* Point_hpp */
