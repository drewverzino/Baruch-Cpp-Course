//
//  main.cpp
//  8.4
//
//  Created by Andrew Verzino on 7/20/25.
//

#include <iostream>
#include <map>
#include <boost/random.hpp>
#include <ctime>
#include <iomanip>

int main() 
{
    // Ask user for number of dice trials
    long numTrials;
    std::cout << "How many trials? ";
    std::cin >> numTrials;

    // Mersenne Twister random number generator
    boost::random::mt19937 myRng;

    // Seed the RNG with current time
    myRng.seed(static_cast<boost::uint32_t>(std::time(0)));

    // Uniform distribution in range [1,6] for dice
    boost::random::uniform_int_distribution<int> six(1,6);

    // Map to hold outcome frequencies
    std::map<int, long> statistics;

    // Run trials and record outcomes
    for (long i = 0; i < numTrials; ++i)
    {
        int outcome = six(myRng);
        ++statistics[outcome];
    }

    // Output percentage of outcomes for each dice value
    std::cout << std::fixed << std::setprecision(4);
    for (int i = 1; i <= 6; ++i)
    {
        double percent = (static_cast<double>(statistics[i]) / numTrials) * 100.0;
        std::cout << "Trial " << i << " has " << percent << "% outcomes" << std::endl;
    }

    return 0;
}
