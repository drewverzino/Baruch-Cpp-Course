//
//  main.cpp
//  8.2
//
//  Created by Andrew Verzino on 7/18/25.
//

#include <iostream>
#include <string>
#include <boost/tuple/tuple.hpp>
#include <boost/tuple/tuple_io.hpp>

// Typedef for a tuple representing a person (name, age, height)
typedef boost::tuple<std::string, int, double> Person;

// Function to print the contents of a Person tuple
void printPerson(const Person& p)
{
    std::cout << "Name: " << boost::get<0>(p)
              << ", Age: " << boost::get<1>(p)
              << ", Height: " << boost::get<2>(p) << std::endl;
}

int main()
{
    // Create several Person tuples
    Person alice("Alice", 30, 1.65);
    Person bob("Bob", 25, 1.80);
    Person carol("Carol", 28, 1.70);

    // Print each person
    printPerson(alice);
    printPerson(bob);
    printPerson(carol);

    // Increment Bob's age using boost::get
    boost::get<1>(bob) += 1;

    // Print Bob after incrementing age
    printPerson(bob);

    return 0;
}
