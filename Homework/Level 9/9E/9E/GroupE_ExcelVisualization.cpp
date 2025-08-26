	//
	//  GroupE_ExcelVisualization.cpp
	//  Level 9 - Group E: Excel Visualization
	//
	//  Complete implementation following homework specifications exactly
	//

#include "EuropeanOption.hpp"
#include "OptionData.hpp"
#include "ExcelDriverMac.hpp"
#include "Utilities.hpp"
#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <list>

	// Global function to produce a mesh array of doubles separated by mesh size h
	// This is REQUIRED by the homework specification
std::vector<double> createMeshArray(double start, double end, double h)
{
	std::vector<double> mesh;
	
	if (h <= 0) {
		std::cerr << "Error: mesh size h must be positive" << std::endl;
		return mesh;
	}
	
	for (double x = start; x <= end + 1e-10; x += h) { // Small epsilon for floating point precision
		mesh.push_back(x);
	}
	
	return mesh;
}

int main()
{
	std::cout << "============================================" << std::endl;
	std::cout << "GROUP E: EXCEL VISUALIZATION" << std::endl;
	std::cout << "Following Level 9 Homework Specifications" << std::endl;
	std::cout << "============================================" << std::endl;
	
		// Initialize Excel driver with proper path
	ExcelDriverMac xl("/Users/amv10802/documents/Baruch C++/homework/Level 9/9E/GroupE_Output/");
	xl.MakeVisible(true);
	
	std::cout << "Excel Driver initialized and made visible." << std::endl;
	std::cout << "CSV files will be generated and opened automatically." << std::endl << std::endl;
	
		// ===================================================================================
		// GROUP E, PART B: Monotonically increasing range of underlying values of S
		// "Say we wish to compute option prices for a monotonically increasing range of
		// underlying values of S, for example 10, 11, 12, …, 50."
		// ===================================================================================
	
	std::cout << "PART B: Computing option prices for monotonically increasing S values" << std::endl;
	std::cout << "Range: S = 10, 11, 12, ..., 50" << std::endl;
	
		// Define option parameters - using a mix of batch parameters for demonstration
	OptionData baseOptionData = {
		.K = 65.0,      // Strike price (from Batch 1)
		.T = 0.25,      // Time to expiry (from Batch 1)
		.r = 0.08,      // Risk-free rate (from Batch 1)
		.sig = 0.30,    // Volatility (from Batch 1)
		.S = 60.0,      // This will be varied
		.b = 0.08,      // Cost of carry = r for stock options
		.type = 'C'     // Will create both calls and puts
	};
	
	std::cout << "Base Option Parameters:" << std::endl;
	std::cout << "  Strike (K): $" << baseOptionData.K << std::endl;
	std::cout << "  Time to expiry (T): " << baseOptionData.T << " years" << std::endl;
	std::cout << "  Risk-free rate (r): " << (baseOptionData.r * 100) << "%" << std::endl;
	std::cout << "  Volatility (σ): " << (baseOptionData.sig * 100) << "%" << std::endl;
	std::cout << "  Cost of carry (b): " << baseOptionData.b << std::endl << std::endl;
	
		// Create the mesh array as specified: "It will be useful to write a global function
		// that produces a mesh array of double separated by a mesh size h."
	std::cout << "Creating mesh array using global function createMeshArray()..." << std::endl;
	std::vector<double> S_values = createMeshArray(10.0, 50.0, 1.0);
	
	std::cout << "Created mesh with " << S_values.size() << " points" << std::endl;
	std::cout << "Range: $" << S_values.front() << " to $" << S_values.back()
	<< " with step size h = 1.0" << std::endl << std::endl;
	
		// "This entails calling the option pricing formulae for each value S and each computed
		// option price will be stored in a std::vector<double> object."
	std::vector<double> callPrices;
	std::vector<double> putPrices;
	
	std::cout << "Computing option prices for each S value..." << std::endl;
	
		// Calculate option prices for each S value
	for (double S : S_values) {
			// Create call option data
		OptionData callData = baseOptionData;
		callData.S = S;
		callData.type = 'C';
		
			// Create put option data
		OptionData putData = baseOptionData;
		putData.S = S;
		putData.type = 'P';
		
			// Create option objects using our EuropeanOption class
		EuropeanOption callOption(callData);
		EuropeanOption putOption(putData);
		
			// Calculate and store prices
		double callPrice = callOption.Price();
		double putPrice = putOption.Price();
		
		callPrices.push_back(callPrice);
		putPrices.push_back(putPrice);
	}
	
	std::cout << "Computed " << callPrices.size() << " call prices and "
	<< putPrices.size() << " put prices" << std::endl;
	
		// Display sample results
	std::cout << "\nSample Results (first 10 values):" << std::endl;
	std::cout << std::setw(6) << "S" << std::setw(12) << "Call Price" << std::setw(12) << "Put Price" << std::endl;
	std::cout << std::string(30, '-') << std::endl;
	
	for (size_t i = 0; i < std::min(size_t(10), S_values.size()); ++i) {
		std::cout << std::fixed << std::setprecision(2)
		<< std::setw(6) << S_values[i]
		<< std::setw(12) << std::setprecision(4) << callPrices[i]
		<< std::setw(12) << putPrices[i] << std::endl;
	}
	std::cout << "..." << std::endl;
	
		// ===================================================================================
		// EXCEL OUTPUT: "Print the output in Excel"
		// ===================================================================================
	
	std::cout << "\nGenerating Excel output as required..." << std::endl;
	
		// Create single curve chart for call prices
	xl.CreateChart(S_values, callPrices,
				   "Call Option Prices - Monotonic S Range",
				   "Underlying Asset Price (S)",
				   "Call Option Price");
	
		// Create single curve chart for put prices
	xl.CreateChart(S_values, putPrices,
				   "Put Option Prices - Monotonic S Range",
				   "Underlying Asset Price (S)",
				   "Put Option Price");
	
		// Create combined chart with both call and put prices
	std::list<std::string> labels;
	labels.push_back("Call Option Price");
	labels.push_back("Put Option Price");
	
	std::list<std::vector<double>> curves;
	curves.push_back(callPrices);
	curves.push_back(putPrices);
	
	xl.CreateChart(S_values, labels, curves,
				   "Call and Put Option Prices",
				   "Underlying Asset Price (S)",
				   "Option Price");
	
		// ===================================================================================
		// ADDITIONAL ANALYSIS: Greeks computation over the same range
		// ===================================================================================
	
	std::cout << "\nComputing Greeks for the same S range..." << std::endl;
	
	std::vector<double> callDeltas;
	std::vector<double> putDeltas;
	std::vector<double> gammas;
	std::vector<double> vegas;
	std::vector<double> callThetas;
	std::vector<double> putThetas;
	
	for (double S : S_values) {
		OptionData callData = baseOptionData;
		callData.S = S;
		callData.type = 'C';
		
		OptionData putData = baseOptionData;
		putData.S = S;
		putData.type = 'P';
		
		EuropeanOption callOption(callData);
		EuropeanOption putOption(putData);
		
		callDeltas.push_back(callOption.Delta());
		putDeltas.push_back(putOption.Delta());
		gammas.push_back(callOption.Gamma()); // Same for calls and puts
		vegas.push_back(callOption.Vega());   // Same for calls and puts
		callThetas.push_back(callOption.Theta());
		putThetas.push_back(putOption.Theta());
	}
	
		// Create Greek charts
	std::list<std::string> deltaLabels;
	deltaLabels.push_back("Call Delta");
	deltaLabels.push_back("Put Delta");
	
	std::list<std::vector<double>> deltaCurves;
	deltaCurves.push_back(callDeltas);
	deltaCurves.push_back(putDeltas);
	
	xl.CreateChart(S_values, deltaLabels, deltaCurves,
				   "Delta - Price Sensitivity",
				   "Underlying Asset Price (S)",
				   "Delta");
	
	xl.CreateChart(S_values, gammas,
				   "Gamma - Convexity",
				   "Underlying Asset Price (S)",
				   "Gamma");
	
	xl.CreateChart(S_values, vegas,
				   "Vega - Volatility Sensitivity",
				   "Underlying Asset Price (S)",
				   "Vega");
	
	std::list<std::string> thetaLabels;
	thetaLabels.push_back("Call Theta");
	thetaLabels.push_back("Put Theta");
	
	std::list<std::vector<double>> thetaCurves;
	thetaCurves.push_back(callThetas);
	thetaCurves.push_back(putThetas);
	
	xl.CreateChart(S_values, thetaLabels, thetaCurves,
				   "Theta - Time Decay",
				   "Underlying Asset Price (S)",
				   "Theta");
	
		// ===================================================================================
		// ADDITIONAL DEMONSTRATION: Different parameter ranges
		// ===================================================================================
	
	std::cout << "\nDemonstrating with different parameter ranges..." << std::endl;
	
		// Demonstrate with Batch 2 parameters over different S range
	OptionData batch2Data = {100.0, 1.0, 0.0, 0.20, 100.0, 0.0, 'C'};
	
	std::cout << "Using Batch 2 parameters (K=100, T=1.0, r=0.0, sig=0.20)" << std::endl;
	std::vector<double> S_values_batch2 = createMeshArray(70.0, 130.0, 2.0);
	
	std::vector<double> callPrices_batch2;
	std::vector<double> putPrices_batch2;
	
	for (double S : S_values_batch2) {
		OptionData callData = batch2Data;
		callData.S = S;
		callData.type = 'C';
		
		OptionData putData = batch2Data;
		putData.S = S;
		putData.type = 'P';
		
		EuropeanOption callOption(callData);
		EuropeanOption putOption(putData);
		
		callPrices_batch2.push_back(callOption.Price());
		putPrices_batch2.push_back(putOption.Price());
	}
	
	std::list<std::string> batch2Labels;
	batch2Labels.push_back("Batch 2 Call (T=1yr)");
	batch2Labels.push_back("Batch 2 Put (T=1yr)");
	
	std::list<std::vector<double>> batch2Curves;
	batch2Curves.push_back(callPrices_batch2);
	batch2Curves.push_back(putPrices_batch2);
	
	xl.CreateChart(S_values_batch2, batch2Labels, batch2Curves,
				   "Batch 2 Parameters - Long Term Options",
				   "Underlying Asset Price (S)",
				   "Option Price");
	
		// ===================================================================================
		// INTRINSIC VALUE COMPARISON
		// ===================================================================================
	
	std::cout << "\nCreating intrinsic value comparison..." << std::endl;
	
		// Calculate intrinsic values for original range
	std::vector<double> callIntrinsic;
	std::vector<double> putIntrinsic;
	
	for (double S : S_values) {
		callIntrinsic.push_back(std::max(S - baseOptionData.K, 0.0));
		putIntrinsic.push_back(std::max(baseOptionData.K - S, 0.0));
	}
	
	std::list<std::string> intrinsicLabels;
	intrinsicLabels.push_back("Call Price");
	intrinsicLabels.push_back("Call Intrinsic Value");
	intrinsicLabels.push_back("Put Price");
	intrinsicLabels.push_back("Put Intrinsic Value");
	
	std::list<std::vector<double>> intrinsicCurves;
	intrinsicCurves.push_back(callPrices);
	intrinsicCurves.push_back(callIntrinsic);
	intrinsicCurves.push_back(putPrices);
	intrinsicCurves.push_back(putIntrinsic);
	
	xl.CreateChart(S_values, intrinsicLabels, intrinsicCurves,
				   "Option Prices vs Intrinsic Values",
				   "Underlying Asset Price (S)",
				   "Value");
	
		// ===================================================================================
		// SUMMARY OUTPUT
		// ===================================================================================
	
	std::cout << "\n============================================" << std::endl;
	std::cout << "GROUP E EXCEL VISUALIZATION COMPLETED" << std::endl;
	std::cout << "============================================" << std::endl;
	std::cout << "Generated Excel charts:" << std::endl;
	std::cout << "1. Call Option Prices - Monotonic S Range" << std::endl;
	std::cout << "2. Put Option Prices - Monotonic S Range" << std::endl;
	std::cout << "3. Combined Call and Put Option Prices" << std::endl;
	std::cout << "4. Delta - Price Sensitivity" << std::endl;
	std::cout << "5. Gamma - Convexity" << std::endl;
	std::cout << "6. Vega - Volatility Sensitivity" << std::endl;
	std::cout << "7. Theta - Time Decay" << std::endl;
	std::cout << "8. Batch 2 Parameters - Long Term Options" << std::endl;
	std::cout << "9. Option Prices vs Intrinsic Values" << std::endl;
	std::cout << std::endl;
	
	std::cout << "Key Implementation Features:" << std::endl;
	std::cout << "✓ Used global function createMeshArray() for mesh generation" << std::endl;
	std::cout << "✓ Computed prices for monotonically increasing S values (10-50)" << std::endl;
	std::cout << "✓ Stored results in std::vector<double> objects as required" << std::endl;
	std::cout << "✓ Generated comprehensive Excel output using ExcelDriverMac" << std::endl;
	std::cout << "✓ Integrated with existing EuropeanOption class from Groups A&B" << std::endl;
	std::cout << "✓ Demonstrated with multiple parameter sets and Greeks" << std::endl;
	std::cout << std::endl;
	
	std::cout << "All CSV files have been generated and should open automatically." << std::endl;
	std::cout << "For manual chart creation in Excel:" << std::endl;
	std::cout << "1. Select all data (Cmd+A)" << std::endl;
	std::cout << "2. Insert > Charts > Line Chart" << std::endl;
	std::cout << "3. Customize titles and axis labels as needed" << std::endl;
	std::cout << "============================================" << std::endl;
	
	return 0;
}
