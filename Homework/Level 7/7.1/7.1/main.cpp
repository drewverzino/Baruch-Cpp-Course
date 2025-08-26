//
//  main.cpp
//  7.1
//
//  Created by Andrew Verzino on 7/15/25.
//

#include <iostream>
#include <list>
#include <vector>
#include <map>

int main()
{
	// List of doubles
    std::list<double> myList = {1.1, 2.2, 3.3};
    std::cout << "List - front: " << myList.front() << ", back: " << myList.back() << std::endl;

    // Vector of doubles
    std::vector<double> myVector = {4.4, 5.5, 6.6};
    myVector.push_back(7.7); // Grow the vector
    std::cout << "Vector - index 1: " << myVector[1] << ", index 3: " << myVector[3] << std::endl;

    // Map from strings to doubles
    std::map<std::string, double> myMap;
    myMap["apple"] = 1.25;
    myMap["banana"] = 0.75;
    myMap["cherry"] = 2.50;
    std::cout << "Map - banana: " << myMap["banana"] << ", cherry: " << myMap["cherry"] << std::endl;
	
	return 0;
}
