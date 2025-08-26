//
//  main.cpp
//  3.6.2
//
//  Created by Andrew Verzino on 7/6/25.
//

#include <iostream>
#include "Shape.hpp"
#include "Point.hpp"
#include "Line.hpp"
#include "Array.hpp"
#include "ArrayException.hpp"
using namespace std;

int main()
{
    // Test Array bounds checking and exception handling
    Array arr; // Default size is 10
    try
    {
        // Try to access an out-of-bounds element
        Point pt = arr[20]; // Index 20 is out of bounds
    }
    catch (const ArrayException& ex)
    {
        std::cout << ex.GetMessage() << std::endl;
    }

    return 0;
}
