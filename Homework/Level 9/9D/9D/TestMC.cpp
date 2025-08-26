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
#include <vector>
#include <algorithm>

	// Namespace for drift/diffusion functions and pointer to OptionData
namespace SDEDefinition
{
	OptionData* data;
	
	double drift(double /*t*/, double X)
	{
		return (data->r) * X;
	}
	
	double diffusion(double /*t*/, double X)
	{
		double betaCEV = data->betaCEV; // elasticity parameter (1.0 for GBM)
		return data->sig * std::pow(X, betaCEV);
	}
	
		// This derivative is unused in Euler–Maruyama but included for completeness
	double diffusionDerivative(double /*t*/, double X)
	{
		double betaCEV = data->betaCEV;
		return 0.5 * data->sig * betaCEV * std::pow(X, 2.0 * betaCEV - 1.0);
	}
}

	// Compute the sample standard deviation of discounted payoffs
double computeStandardDeviation(const std::vector<double>& payoffs,
								double discountedMean,
								long M,
								double r,
								double T)
{
	double sumSquaredDiff = 0.0;
	for (double payoff : payoffs)
	{
		double discountedPayoff = payoff * std::exp(-r * T);
		double diff = discountedPayoff - discountedMean;
		sumSquaredDiff += diff * diff;
	}
		// Sample variance = sum / (M - 1)
	double variance = sumSquaredDiff / static_cast<double>(M - 1);
	return std::sqrt(variance);
}

	// Compute the standard error of the Monte Carlo estimate
double computeStandardError(double standardDeviation, long M)
{
	return standardDeviation / std::sqrt(static_cast<double>(M));
}

int main()
{
	std::cout << "1-factor MC with explicit Euler\n";
	
		// Set up option parameters (Batch 2 by default; change as needed)
	OptionData myOption;
	myOption.K      = 100.0;
	myOption.T      = 1.0;
	myOption.r      = 0.0;
	myOption.sig    = 0.20;
	myOption.H      = 0.0;   // Unused here
	myOption.D      = 0.0;   // Unused here
	myOption.betaCEV= 1.0;   // Elasticity parameter (1.0 for GBM)
	myOption.scale  = 1.0;   // Unused here
	myOption.type   = 1;     // 1 = call, -1 = put
	
	double S_0 = 100.0;
	double exact_price = 7.96557;  // Exact Black–Scholes price for comparison
	
		// Read number of time steps (NT)
	long N = 100;
	std::cout << "Number of subintervals in time: ";
	std::cin >> N;
	
		// Create time mesh [0, T]
	Range<double> timeRange(0.0, myOption.T);
	std::vector<double> tMesh = timeRange.mesh(N);
	
		// Read number of simulations (NSIM)
	long NSim = 50000;
	std::cout << "Number of simulations: ";
	std::cin >> NSim;
	
		// Time step size
	double k    = myOption.T / static_cast<double>(N);
	double sqrk = std::sqrt(k);
	
		// Normal random number generator
	NormalGenerator* myNormal = new BoostNormal();
	
	using namespace SDEDefinition;
	SDEDefinition::data = &myOption;
	
		// Accumulators
	double sumPayoff = 0.0;
	long   coun      = 0;  // How often the simulated path hits zero or below
	
		// Store payoffs for SD/SE calculations
	std::vector<double> payoffs;
	payoffs.reserve(NSim);
	
		// Monte Carlo loop
	for (long i = 1; i <= NSim; ++i)
	{
		if (i % 10000 == 0)
			std::cout << i << std::endl;  // Progress every 10,000 simulations
		
		double VOld = S_0;
		double VNew = VOld;
		
			// Simulate one path
		for (std::size_t j = 1; j < tMesh.size(); ++j)
		{
			double dW = myNormal->getNormal(); // Standard normal increment
			VNew = VOld
			+ (k    * drift(tMesh[j - 1], VOld))
			+ (sqrk * diffusion(tMesh[j - 1], VOld) * dW);
			VOld = VNew;
			
			if (VNew <= 0.0)
				coun++;
		}
		
			// Compute payoff (call if type == 1, put if type == -1)
		double payoff = myOption.myPayOffFunction(VNew);
		payoffs.push_back(payoff);
		sumPayoff += payoff;
	}
	
		// Compute discounted price
	double discountedMean = (sumPayoff / static_cast<double>(NSim)) * std::exp(-myOption.r * myOption.T);
	
		// Standard deviation and error
	double sd = computeStandardDeviation(payoffs, discountedMean, NSim, myOption.r, myOption.T);
	double se = computeStandardError(sd, NSim);
	
		// Output results
	std::cout << "Monte Carlo price (discounted): " << discountedMean << std::endl;
	std::cout << "Absolute error vs exact:       " << std::abs(discountedMean - exact_price) << std::endl;
	std::cout << "Standard deviation (disc.):    " << sd << std::endl;
	std::cout << "Standard error:                " << se << std::endl;
	std::cout << "Number of times process hit zero: " << coun << std::endl;
	
	delete myNormal;
	return 0;
}
