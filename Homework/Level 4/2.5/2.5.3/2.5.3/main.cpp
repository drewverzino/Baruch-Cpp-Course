//
//  main.cpp
//  2.5.3
//
//  Created by Andrew Verzino on 6/29/25.
//

#include <iostream>
#include "Point.hpp"
#include "Array.hpp"

int main()
{
    // ----------- Default 10-element array -----------
    Array a;
    std::cout << "a.Size() = " << a.Size() << '\n';

    // ----------- Set/Get via member functions -------
    a.SetElement(0, Point(1, 1));
    std::cout << "a.GetElement(0) = " << a.GetElement(0) << '\n';

    // ----------- operator[] write -------------------
    for (std::size_t i = 0; i < a.Size(); ++i)
    {
        a[i] = Point(i, i * 2); 
    }

    // ----------- operator[] read --------------------
    for (std::size_t i = 0; i < a.Size(); ++i)
    {
        std::cout << "a[" << i << "] = " << a[i] << '\n';
    }

    // ----------- Sized constructor + copy ctor -------
    Array b(3);
    b[0] = Point(7, 7);
    b[1] = Point(8, 8);
    b[2] = Point(9, 9);

    Array c = b; // Deep copy
    std::cout << "c[1] = " << c[1] << '\n';

    // ----------- Assignment operator -----------------
    a = b;
    std::cout << "After a = b, a[1] = " << a[1] << '\n';

    return 0;
}

