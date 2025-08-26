//
//  main.cpp
//  9B
//
//  Created by Andrew Verzino on 7/20/25.
//

#include "EuropeanOption.hpp"
#include "PerpetualAmericanOption.hpp"
#include "OptionData.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>

	// A global utility function to generate a sequence of numbers (a mesh).
std::vector<double> GenerateMesh(double start, double end, double step)
{
	std::vector<double> mesh;
	for (double i = start; i <= end; i += step)
	{
		mesh.push_back(i);
	}
	return mesh;
}

	// Generic Matrix Pricer
template <typename OptionType>
std::vector<double> MatrixPricer(const std::vector<OptionData>& options)
{
	std::vector<double> prices;
	prices.reserve(options.size());
	
	for (const auto& data : options)
	{
		OptionType option(data);
		prices.push_back(option.Price());
	}
	return prices;
}

int main()
{
	std::cout << std::fixed << std::setprecision(6);
	
		// ======================= Perpetual American: Batch check (B-b) =======================
	OptionData pa_batch = {100.0, /*T unused*/ 0.0, 0.1, 0.1, 110.0, 0.02, 'C'};
	PerpetualAmericanOption pa_call(pa_batch);
	pa_batch.type = 'P';
	PerpetualAmericanOption pa_put(pa_batch);
	
	std::cout << "Perpetual American (K=100,sig=0.1,r=0.1,b=0.02,S=110)" << std::endl;
	std::cout << "  Call: " << pa_call.Price() << " (target 18.5035)" << std::endl;
	std::cout << "  Put : " << pa_put.Price()  << " (target 3.03106)" << std::endl << std::endl;
	
		// ======================= Vector over S (B-c) =======================
	OptionData pa_base = {100.0, 0.0, 0.1, 0.1, 0.0, 0.02, 'C'};
	std::vector<double> sMesh = GenerateMesh(10.0, 50.0, 1.0);
	std::cout << "S  | Call_Perp | Put_Perp" << std::endl;
	for (double s : sMesh) {
		pa_base.S = s;
		PerpetualAmericanOption copt(pa_base);
		pa_base.type = 'P';
		PerpetualAmericanOption popt(pa_base);
		std::cout << std::setw(3) << s << " | "
		<< std::setw(9) << copt.Price() << " | "
		<< std::setw(9) << popt.Price() << std::endl;
		pa_base.type = 'C';
	}
	std::cout << std::endl;
	
		// ======================= Matrix pricer (B-d) vary S and sigma =======================
	std::vector<double> sigVals = GenerateMesh(0.05, 0.30, 0.05);
	std::vector<double> sVals   = GenerateMesh(50.0, 150.0, 25.0);
	
	std::cout << "Perpetual American Call Price Matrix (rows: sigma, cols: S)" << std::endl;
	std::cout << "       ";
	for (double sVal : sVals) std::cout << std::setw(10) << sVal;
	std::cout << std::endl;
	for (double sig : sigVals) {
		std::cout << "sig=" << sig;
		std::vector<OptionData> grid;
		for (double sVal : sVals) {
			grid.push_back({100.0, 0.0, 0.1, sig, sVal, 0.02, 'C'});
		}
		auto row = MatrixPricer<PerpetualAmericanOption>(grid);
		for (double p : row) std::cout << std::setw(10) << p;
		std::cout << std::endl;
	}
	std::cout << std::endl;
	
	return 0;
}
