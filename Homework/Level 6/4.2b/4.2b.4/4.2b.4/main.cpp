//
//  main.cpp
//  4.2b.4
//
//  Created by Andrew Verzino on 7/10/25.
//

#include <iostream>
#include "Stack.hpp"
#include "OutOfBoundsException.hpp"
using namespace std;

int main() 
{
	// Create a stack with capacity 3
    Stack<int> s(3);

    std::cout << "Pushing 1, 2, 3 onto the stack...\n";
    s.Push(1);
    s.Push(2);
    s.Push(3);

    // Attempt a 4th push: should trigger Array's out-of-bounds exception
    std::cout << "Attempting to push 4th element (expect exception)…\n";
    try
    {
        s.Push(4);   // stack is full
    }
    catch (const OutOfBoundsException ex)
    {
        std::cout << "Caught exception: " << ex.GetMessage() << '\n';
    }

    // Pop all three elements (LIFO order: 3, 2, 1)
    std::cout << "Popping elements:\n";
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "  " << s.Pop() << '\n';
    }

    // Attempt to pop from empty stack: should again throw
    std::cout << "Attempting Pop() on empty stack (expect exception)…\n";
    try
    {
        s.Pop();
    }
	catch (const OutOfBoundsException ex)
	{
		std::cout << "Caught exception: " << ex.GetMessage() << '\n';
	}

    return 0;
}
