//
//  main.cpp
//  7.2
//
//  Created by Andrew Verzino on 7/15/25.
//

#include <iostream>
#include <list>
#include <vector>
#include <map>
#include <string>

// Sum over container
template <typename T>
double Sum(const T& container)
{
    double sum = 0.0;
    typename T::const_iterator it;
    for (it = container.begin(); it != container.end(); ++it)
	{
        sum += *it;
    }
    return sum;
}

// Sum over range of iterators
template <typename Iter>
double Sum(Iter begin, Iter end)
{
    double sum = 0.0;
    for (Iter it = begin; it != end; ++it)
	{
        sum += *it;
    }
    return sum;
}

int main() {
    std::list<double> myList = {1.0, 2.0, 3.0};
    std::vector<double> myVector = {4.0, 5.0, 6.0};
    std::map<std::string, double> myMap = {{"a", 7.0}, {"b", 8.0}, {"c", 9.0}};

    std::cout << "Sum of list: " << Sum(myList) << std::endl;
    std::cout << "Sum of vector: " << Sum(myVector) << std::endl;

    std::vector<double> myRange = {10.0, 20.0, 30.0};
    std::cout << "Sum (range): " << Sum(myRange.begin(), myRange.end()) << std::endl;

    return 0;
}
