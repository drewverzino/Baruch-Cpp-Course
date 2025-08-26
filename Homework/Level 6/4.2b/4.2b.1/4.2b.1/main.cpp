//
//  main.cpp
//  4.2b.1
//
//  Created by Andrew Verzino on 7/7/25.
//

#include <iostream>
#include "Array.hpp"
using namespace std;

int main() 
{
	Array<int> intArray1;
	Array<int> intArray2;
	Array<double> doubleArray;
	cout << intArray1.DefaultSize() << endl;
	cout << intArray2.DefaultSize() << endl;
	cout << doubleArray.DefaultSize() << endl;
	intArray1.DefaultSize(15);
	cout << intArray1.DefaultSize() << endl;
	cout << intArray2.DefaultSize() << endl;
	cout << doubleArray.DefaultSize() << endl;
	return 0;
}
