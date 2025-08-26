//
//  main.cpp
//  2.5.2
//
//  Created by Andrew Verzino on 6/29/25.
//

#include <iostream>
#include "Point.hpp"

int main()
{
	/* ---- step 1 : array of pointers on heap ----------------------*/
	std::size_t size = 3;
	Point** arr = new Point*[size];			/* array lives on heap  */
	
	/* ---- step 2 : allocate each Point separately ----------------*/
	arr[0] = new Point();					/* default ctor        */
	arr[1] = new Point(3.0, 4.0);			/* custom (x,y)        */
	arr[2] = new Point(*arr[1]);			/* copy ctor           */
	
	/* ---- step 3 : first loop – print ----------------------------*/
	std::cout << "Array contents:\n";
	for (std::size_t i = 0; i < size; ++i)
	{
		std::cout << "arr[" << i << "] → " << *arr[i] << '\n';
	}
	
	/* ---- step 4 : second loop – delete each Point ---------------*/
	for (std::size_t i = 0; i < size; ++i)
	{
		delete arr[i];						/* destroy each object */
	}
	
	/* ---- step 5 : delete the pointer array itself ---------------*/
	delete[] arr;							/* MUST use [] here    */
	
	return 0;
}

