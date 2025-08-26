//
//  main.cpp
//  4.2b.3
//
//  Created by Andrew Verzino on 7/10/25.
//

#include <iostream>
#include "Array.hpp"
#include "NumericArray.hpp"
#include "PointArray.hpp"
using namespace std;

int main() 
{
	// ------------------------------------------------------------------
    // 1. Construct a PointArray with three points
    // ------------------------------------------------------------------
    PointArray pa(3);

    pa.SetElement(0, Point(0.0, 0.0));   // P0
    pa.SetElement(1, Point(3.0, 4.0));   // P1 — distance to P0 =  5
    pa.SetElement(2, Point(0.0, 4.0));   // P2 — distances:
                                         //   P0→P2 = 4
                                         //   P1→P2 = 3
                                         // Total pair-wise sum = 12

    std::cout << "Array size: " << pa.Size() << '\n';
    std::cout << "pa[1] = " << pa[1] << " (via operator[])\n";

    // ------------------------------------------------------------------
    // 2. Test Length() — should be 12.0 for this configuration
    // ------------------------------------------------------------------
    double length = pa.Length();
    std::cout << "Total pair-wise length = " << length << '\n';

    // Sanity check
    std::cout << "[Expected]            = 12.00 -> "
              << ((std::abs(length - 12.0) < 1e-9) ? "PASS" : "FAIL")
              << "\n\n";

    // ------------------------------------------------------------------
    // 3. Copy constructor
    // ------------------------------------------------------------------
    PointArray paCopy(pa);
    std::cout << "Copy constructed array length = " << paCopy.Length() << '\n';

    // ------------------------------------------------------------------
    // 4. Assignment operator & self-assignment safety
    // ------------------------------------------------------------------
    PointArray paAssign;
    paAssign = pa;                       // assignment
    paAssign = paAssign;                 // self-assignment (should be no-op)
    std::cout << "Assigned array length = " << paAssign.Length() << '\n';

    // ------------------------------------------------------------------
    // 5. Mutate an element and show Length() updates correctly
    // ------------------------------------------------------------------
    pa.SetElement(2, Point(1.0, 1.0));   // change P2
    std::cout << "After changing P2 -> " << pa[2] << '\n';
    std::cout << "New pair-wise length  = " << pa.Length() << '\n';

    return 0;
}