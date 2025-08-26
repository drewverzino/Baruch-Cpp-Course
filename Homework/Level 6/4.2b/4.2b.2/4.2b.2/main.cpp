//
//  main.cpp
//  4.2b.2
//
//  Created by Andrew Verzino on 7/10/25.
//

#include <iostream>
#include "Array.hpp"
#include "NumericArray.hpp"
using namespace std;

int main() 
{
	Array<int> intArray1;
	Array<int> intArray2;
	NumericArray<int> numArray1(5);
	NumericArray<int> numArray2(5);

	// Fill arrays with values
	for (int i = 0; i < 5; ++i)
	{
		numArray1[i] = i + 1; // 1,2,3,4,5
		numArray2[i] = (i + 1) * 2; // 2,4,6,8,10
	}

	// Test addition
	NumericArray<int> sumArray = numArray1 + numArray2;
	cout << "Sum array: ";
	for (int i = 0; i < 5; ++i)
		cout << sumArray[i] << " ";
	cout << endl;

	// Test scalar multiplication
	NumericArray<int> scaledArray = numArray1 * 3;
	cout << "Scaled array: ";
	for (int i = 0; i < 5; ++i)
		cout << scaledArray[i] << " ";
	cout << endl;

	// Test dot product
	int dotProduct = numArray1.DotProduct(numArray2);
	cout << "Dot product: " << dotProduct << endl;

	// Assumptions: The type used as template argument must support +, *, and assignment operators.
	// For example, int, double, etc. work. 
	// You cannot use Point objects unless Point supports these operators (operator+, operator*, etc.).
	// If Point does not support these, NumericArray<Point> will not compile.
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
