//
//  main.cpp
//  9A
//
//  Created by Andrew Verzino on 7/20/25.
//

#include "EuropeanOption.hpp"
#include "OptionData.hpp"

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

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

	// Generic Matrix Greek Pricer
template <typename OptionType>
std::vector<double> MatrixGreekPricer(const std::vector<OptionData>& options, const std::string& greekType)
{
	std::vector<double> greeks;
	greeks.reserve(options.size());
	
	for (const auto& data : options)
	{
		OptionType option(data);
		if (greekType == "Delta")
		{
			greeks.push_back(option.Delta());
		}
		else if (greekType == "Gamma")
		{
			greeks.push_back(option.Gamma());
		}
			// Note: Could be extended for Vega, Theta etc. if needed for matrix pricing.
	}
	return greeks;
}

int main()
{
		// Set output precision for readability
	std::cout << std::fixed << std::setprecision(6);
	
		// -------------------------------------------------------------------------
		// 1. Exact pricing for all four batches
		// -------------------------------------------------------------------------
	std::cout << "========================= Exact Pricing =========================" << std::endl;
	std::vector<OptionData> batches;
		// Batch 1
	batches.push_back({65.0, 0.25, 0.08, 0.30, 60.0, 0.08, 'C'});
		// Batch 2
	batches.push_back({100.0, 1.0, 0.0, 0.20, 100.0, 0.0, 'C'});
		// Batch 3
	batches.push_back({10.0, 1.0, 0.12, 0.50, 5.0, 0.12, 'C'});
		// Batch 4
	batches.push_back({100.0, 30.0, 0.08, 0.30, 100.0, 0.08, 'C'});
	
	for (std::size_t i = 0; i < batches.size(); ++i) {
		OptionData callData = batches[i];
		OptionData putData = callData;
		putData.type = 'P';
		EuropeanOption callOpt(callData);
		EuropeanOption putOpt(putData);
		std::cout << "Batch " << (i + 1) << ": "
		<< "S=" << callData.S << ", K=" << callData.K
		<< ", T=" << callData.T << ", r=" << callData.r
		<< ", sig=" << callData.sig << std::endl;
		std::cout << "  Call Price = " << callOpt.Price()
		<< ",  Put Price = " << putOpt.Price() << std::endl;
	}
	std::cout << std::endl;
	
		// -------------------------------------------------------------------------
		// 2. Put‑call parity: compute call from put and put from call; parity check
		// -------------------------------------------------------------------------
	std::cout << "======================= Put‑Call Parity ========================" << std::endl;
	for (std::size_t i = 0; i < batches.size(); ++i) {
		OptionData data = batches[i];
		OptionData putData = data;
		putData.type = 'P';
		EuropeanOption callOpt(data);
		EuropeanOption putOpt(putData);
		double callPrice = callOpt.Price();
		double putPrice  = putOpt.Price();
			// Compute put from call and call from put via parity
		double putFromCall  = callPrice - data.S + data.K * std::exp(-data.r * data.T);
		double callFromPut  = putPrice + data.S - data.K * std::exp(-data.r * data.T);
			// Parity residual (should be ~0)
		double parityDiff = (callPrice + data.K * std::exp(-data.r * data.T)) - (putPrice + data.S);
		std::cout << "Batch " << (i + 1) << ":"
		<< "  Parity residual = " << parityDiff << std::endl;
		std::cout << "    Put from Call = " << putFromCall
		<< ", Call from Put = " << callFromPut << std::endl;
	}
	std::cout << std::endl;
	
		// -------------------------------------------------------------------------
		// 3. Price options across a mesh of underlying values (S = 10..50)
		// -------------------------------------------------------------------------
	std::cout << "============= Pricing over Underlying Price Mesh ==============" << std::endl;
	OptionData baseMeshData = {100.0, 1.0, 0.05, 0.20, 0.0, 0.05, 'C'};
	std::vector<double> sMesh = GenerateMesh(10.0, 50.0, 1.0);
	std::vector<double> priceMesh;
	std::vector<double> putPriceMesh;
	priceMesh.reserve(sMesh.size());
	putPriceMesh.reserve(sMesh.size());
	for (double sVal : sMesh) {
		OptionData d = baseMeshData;
		d.S = sVal;
		EuropeanOption callOpt(d);
		d.type = 'P';
		EuropeanOption putOpt(d);
		priceMesh.push_back(callOpt.Price());
		putPriceMesh.push_back(putOpt.Price());
	}
	std::cout << "  S     |  CallPrice  |  PutPrice" << std::endl;
	std::cout << "-----------------------------------------" << std::endl;
	for (std::size_t i = 0; i < sMesh.size(); ++i) {
		std::cout << std::setw(6) << sMesh[i] << " | "
		<< std::setw(10) << priceMesh[i] << " | "
		<< std::setw(10) << putPriceMesh[i] << std::endl;
	}
	std::cout << std::endl;
	
		// -------------------------------------------------------------------------
		// 4. Two‑dimensional matrix pricing (vary S and sigma)
		// -------------------------------------------------------------------------
	std::cout << "=============== Two‑Dimensional Matrix Pricing ===============" << std::endl;
	std::vector<double> sigmaVals = GenerateMesh(0.1, 0.5, 0.1);
	std::vector<double> sValsForMatrix = GenerateMesh(50.0, 100.0, 10.0);
	std::cout << "       ";
	for (double sVal : sValsForMatrix) {
		std::cout << std::setw(10) << sVal;
	}
	std::cout << std::endl;
	for (double sigma : sigmaVals) {
		std::cout << "sig=" << sigma;
		for (double sVal : sValsForMatrix) {
			OptionData d = {100.0, 1.0, 0.05, sigma, sVal, 0.05, 'C'};
			EuropeanOption opt(d);
			std::cout << std::setw(10) << opt.Price();
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	
		// -------------------------------------------------------------------------
		// 5. Greeks across the S mesh
		// -------------------------------------------------------------------------
	std::cout << "================== Greeks across S Mesh ==================" << std::endl;
	std::vector<double> deltaMesh;
	std::vector<double> gammaMesh;
	for (double sVal : sMesh) {
		OptionData d = baseMeshData;
		d.S = sVal;
		EuropeanOption callOpt(d);
		deltaMesh.push_back(callOpt.Delta());
		gammaMesh.push_back(callOpt.Gamma());
	}
	std::cout << "  S     |   Delta     |   Gamma" << std::endl;
	std::cout << "-----------------------------------------" << std::endl;
	for (std::size_t i = 0; i < sMesh.size(); ++i) {
		std::cout << std::setw(6) << sMesh[i] << " | "
		<< std::setw(10) << deltaMesh[i] << " | "
		<< std::setw(10) << gammaMesh[i] << std::endl;
	}
	std::cout << std::endl;
	
		// -------------------------------------------------------------------------
		// 6. Finite‑difference approximation sensitivity to h
		// -------------------------------------------------------------------------
	std::cout << "======= Finite‑Difference Approximation Sensitivity =======" << std::endl;
	OptionData fdData = {100.0, 0.5, 0.1, 0.36, 105.0, 0.0, 'C'};
	EuropeanOption fdOpt(fdData);
	double exactDelta = fdOpt.Delta();
	std::cout << "Exact Delta: " << exactDelta << std::endl;
	for (double h : {0.1, 0.01, 0.001}) {
		double approxDelta = fdOpt.DeltaDividedDifference(h);
		double err = std::fabs(approxDelta - exactDelta);
		std::cout << "h=" << h << "  approxΔ=" << approxDelta
		<< "  error=" << err << std::endl;
	}
	std::cout << std::endl;
	
	return 0;
}
