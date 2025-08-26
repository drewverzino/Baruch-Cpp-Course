//
//  main.cpp
//  3.5.4
//
//  Created by Andrew Verzino on 7/3/25.
//

#include <iostream>
#include "Shape.hpp"
#include "Point.hpp"
#include "Line.hpp"
using namespace std;

int main()
{
	Shape* shapes[10];
	shapes[0]=new Line;
	shapes[1]=new Point;
	
	shapes[9]=new Line(Point(1.0, 2.5), Point(3.4, 5.2));
	for (int i=0; i!=10; i++) shapes[i]->Draw();
	for (int i=0; i!=10; i++) delete shapes[i];

    return 0;
}
