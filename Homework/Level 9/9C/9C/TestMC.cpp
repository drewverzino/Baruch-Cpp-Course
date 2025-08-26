// HardCoded.cpp
//
// C++ code to price an option, essential algorithms.
//
// We take CEV model with a choice of the elaticity parameter
// and the Euler method. We give option price and number of times
// S hits the origin.
//
// (C) Datasim Education BC 2008-2011
//

#include "OptionData.hpp"
#include "UtilitiesDJD/RNG/NormalGenerator.hpp"
#include "UtilitiesDJD/Geometry/Range.hpp"
#include "UtilitiesDJD/Geometry/Range.cpp"

#include <cmath>
#include <iostream>
#include <algorithm>  // For std::max

template <class T>
void print(const std::vector<T>& myList)
{  // A generic print function for vectors
	
	std::cout << "\nSize of vector is " << myList.size() << "\n[";
	
	typename std::vector<T>::const_iterator i;
	for (i = myList.begin(); i != myList.end(); ++i)
	{
		std::cout << *i << ",";
	}
	
	std::cout << "]\n";
}

namespace SDEDefinition
{ // Defines drift + diffusion + data used by the SDE
	
	OptionData* data; // Pointer to option parameters for the SDE
	
	double drift(double /*t*/, double X)
	{ // Drift term: r * X
		return (data->r) * X;
	}
	
	double diffusion(double /*t*/, double X)
	{ // Diffusion term: sigma * X (CEV with beta=1)
		double betaCEV = 1.0;
		return data->sig * std::pow(X, betaCEV);
	}
	
	double diffusionDerivative(double /*t*/, double X)
	{ // Diffusion derivative (unused in this simulation)
		double betaCEV = 1.0;
		return 0.5 * (data->sig) * (betaCEV) * std::pow(X, 2.0 * betaCEV - 1.0);
	}
} // End of namespace

int main()
{
	std::cout << "1-factor MC with explicit Euler\n";
	
	OptionData myOption;
	myOption.K = 100.0;   // Strike price
	myOption.T = 30.0;    // Expiry time in years
	myOption.r = 0.08;    // Risk-free rate
	myOption.sig = 0.30;  // Volatility
	myOption.type = 'P';  // 'C' for call, 'P' for put
	
	double S_0 = 100.0;   // Initial stock price
	
		// Read number of subintervals in time (NT)
	long N = 100;
	std::cout << "Number of subintervals in time: ";
	std::cin >> N;
	
		// Create the time mesh [0, T]
	Range<double> range(0.0, myOption.T);
	std::vector<double> x = range.mesh(N);
	
		// Read number of simulations (NSIM)
	long NSim = 50000;
	std::cout << "Number of simulations: ";
	std::cin >> NSim;
	
		// Time step size
	double k = myOption.T / static_cast<double>(N);
	double sqrk = std::sqrt(k);
	
		// Normal random number generator
	NormalGenerator* myNormal = new BoostNormal();
	
	using namespace SDEDefinition;
	SDEDefinition::data = &myOption;
	
	double price = 0.0;   // Sum of discounted payoffs
	long coun = 0;        // Number of times the process hits zero or below
	
		// Monte Carlo simulation loop
	for (long i = 1; i <= NSim; ++i)
	{
			// Progress status every 10,000 iterations
		if ((i % 10000) == 0)
		{
			std::cout << i << std::endl;
		}
		
		double VOld = S_0;
		double VNew = VOld;
		
			// Generate one path
		for (std::size_t index = 1; index < x.size(); ++index)
		{
			double dW = myNormal->getNormal(); // Standard normal increment
			
				// Euler–Maruyama step: VNew = VOld + k * drift + sqrt(k) * diffusion * dW
			VNew = VOld
			+ (k    * drift(x[index - 1], VOld))
			+ (sqrk * diffusion(x[index - 1], VOld) * dW);
			
			VOld = VNew;
			
			if (VNew <= 0.0)
			{
				coun++;
			}
		}
		
			// Payoff at expiry
		double payoff = 0.0;
		if (myOption.type == 'C')
		{   // Call option payoff
			payoff = std::max(VNew - myOption.K, 0.0);
		}
		else
		{   // Put option payoff
			payoff = std::max(myOption.K - VNew, 0.0);
		}
		
		price += payoff;
	}
	
		// Discount the average payoff back to present value
	price = (price / static_cast<double>(NSim)) * std::exp(-myOption.r * myOption.T);
	
		// Cleanup
	delete myNormal;
	
	std::cout << "Option price (discounted): " << price << std::endl;
	std::cout << "Number of times the process hit zero: " << coun << std::endl;
	
	return 0;
}
