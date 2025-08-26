//
//  main.cpp
//  7.3
//
//  Created by Andrew Verzino on 7/15/25.
//

#include <iostream>
#include <vector>
#include <algorithm>

// Global function
bool IsLessThan5(double x) 
{
    return x < 5.0;
}

// Functor
class LessThan 
{
private:
    double threshold;
public:
    LessThan(double val) : threshold(val) {}
    bool operator () (double x) const
	{
        return x < threshold;
    }
};

int main() 
{
    std::vector<double> myData = {1.2, 4.5, 6.7, 3.3, 9.9, 2.1};

    // Use global function
    int countGlobal = std::count_if(myData.begin(), myData.end(), IsLessThan5);
    std::cout << "Count using global function: " << countGlobal << std::endl;

    // Use functor
    LessThan checker(5.0);
    int countFunctor = std::count_if(myData.begin(), myData.end(), checker);
    std::cout << "Count using functor object: " << countFunctor << std::endl;

    return 0;
}
