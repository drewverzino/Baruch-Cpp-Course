//
//  main.cpp
//  3.5.3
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
	Shape* shapes[3];
	
	cout << "shapes[0]" << endl;
	shapes[0] = new Shape;
	
	cout << "shapes[1]" << endl;
	shapes[1] = new Point;
	
	cout << "shapes[2]" << endl;
	shapes[2] = new Line;
	for (int i=0; i!=3; i++)
	{
		cout << "deleting shapes[" << i << "]" << endl;
		delete shapes[i];
	}

    return 0;
}
