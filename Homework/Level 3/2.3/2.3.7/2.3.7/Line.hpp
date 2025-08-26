//
//  Line.hpp
//  2.3.7
//
//  Created by Andrew Verzino on 6/23/25.
//

#ifndef Line_hpp
#define Line_hpp

#include <stdio.h>
#include <string>
#include <iostream>
#include <sstream>
#include "Point.hpp"

class Line
{
private:
	Point m_p1;		/* start point */
	Point m_p2;		/* end point */
	
public:
	/*--------------------- constructors / destructor ----------------*/
	Line();										/* default : (0,0) and (0,0)     */
	Line(const Point& p1, const Point& p2);		/* custom  : (x1,y1) and (x2,y2) */
	Line(const Line& other);					/* copy                          */
	~Line();									/* destructor                    */
	
	/*--------------------- getters -------------------------*/
	Point P1() const;
	Point P2() const;
	
	/*--------------------- setters -------------------------*/
	void P1(const Point& other) { m_p1 = other; };
	void P2(const Point& other) { m_p2 = other; };
	
	/*--------------------- utility ----------------------------------*/
	std::string ToString() const; 				/* Line --- ... */
	double Length() const; 						/* Calculate the length of the line via distance between start and end points */
};

/*--------------------- inline getter implementations ----------------------------------*/
inline Point Line::P1() const { return m_p1; };
inline Point Line::P2() const { return m_p2; };

#endif /* Line_hpp */
