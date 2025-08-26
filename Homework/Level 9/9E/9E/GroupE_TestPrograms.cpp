////
////  GroupE_TestPrograms.cpp
////  9E
////
////  Created by Andrew Verzino on 8/5/25.
////
//
//#include <stdio.h>
//#include "EuropeanOption.hpp"
//#include "OptionData.hpp"
//#include "ExcelDriverMac.hpp"
//#include "Utilities.hpp"
//#include <iostream>
//#include <vector>
//#include <iomanip>
//#include <string>
//#include <list>
//
//	// Global function to produce mesh array - EXACTLY as specified in homework
//std::vector<double> produceMeshArray(double start, double end, double h)
//{
//	std::vector<double> mesh;
//	
//	if (h <= 0) {
//		throw std::invalid_argument("Mesh size h must be positive");
//	}
//	
//		// Generate mesh points separated by h
//	for (double point = start; point <= end + 1e-10; point += h) {
//		mesh.push_back(point);
//	}
//	
//	return mesh;
//}
//
//	// Test function similar to the provided Excel test programs
//void testSingleOptionCurve()
//{
//	std::cout << "\n=== Testing Single Option Curve (Similar to TestSingleCurve.cpp) ===" << std::endl;
//	
//		// Create Excel driver
//	ExcelDriverMac xl("/Users/amv10802/documents/Baruch C++/homework/Level 9/9E/TestSingle/");
//	xl.MakeVisible(true);
//	
//		// Option parameters
//	OptionData optionData = {65.0, 0.25, 0.08, 0.30, 60.0, 0.08, 'C'};
//	
//		// Create mesh for underlying prices
//	std::vector<double> S_range = produceMeshArray(10.0, 50.0, 1.0);
//	std::vector<double> callPrices;
//	
//		// Calculate call prices for each S
//	for (double S : S_range) {
//		OptionData data = optionData;
//		data.S = S;
//		data.type = 'C';
//		
//		EuropeanOption option(data);
//		callPrices.push_back(option.Price());
//	}
//	
//		// Create single curve chart
//	xl.CreateChart(S_range, callPrices,
//				   "Single Call Option Curve",
//				   "Asset Price (S)",
//				   "Call Price");
//	
//	std::cout << "Generated single call option curve with " << callPrices.size() << " points" << std::endl;
//}
//
//void testTwoOptionCurves()
//{
//	std::cout << "\n=== Testing Two Option Curves (Similar to TestTwoCurve.cpp) ===" << std::endl;
//	
//	ExcelDriverMac xl("/Users/amv10802/documents/Baruch C++/homework/Level 9/9E/TestTwo/");
//	xl.MakeVisible(true);
//	
//	OptionData optionData = {100.0, 1.0, 0.0, 0.20, 100.0, 0.0, 'C'};
//	
//	std::vector<double> S_range = produceMeshArray(70.0, 130.0, 2.0);
//	std::vector<double> callPrices;
//	std::vector<double> putPrices;
//	
//	for (double S : S_range) {
//			// Call option
//		OptionData callData = optionData;
//		callData.S = S;
//		callData.type = 'C';
//		EuropeanOption callOption(callData);
//		callPrices.push_back(callOption.Price());
//		
//			// Put option
//		OptionData putData = optionData;
//		putData.S = S;
//		putData.type = 'P';
//		EuropeanOption putOption(putData);
//		putPrices.push_back(putOption.Price());
//	}
//	
//		// Create individual charts
//	xl.CreateChart(S_range, callPrices, "Call Option (Batch 2)", "S", "Call Price");
//	xl.CreateChart(S_range, putPrices, "Put Option (Batch 2)", "S", "Put Price");
//	
//		// Create combined chart
//	std::list<std::string> labels;
//	labels.push_back("Call Option");
//	labels.push_back("Put Option");
//	
//	std::list<std::vector<double>> curves;
//	curves.push_back(callPrices);
//	curves.push_back(putPrices);
//	
//	xl.CreateChart(S_range, labels, curves, "Call and Put Options", "Asset Price", "Option Price");
//	
//	std::cout << "Generated two option curves with combined chart" << std::endl;
//}
//
//void testMultipleOptionCurves()
//{
//	std::cout << "\n=== Testing Multiple Option Curves (Similar to TestMultipleCurve.cpp) ===" << std::endl;
//	
//	ExcelDriverMac xl("/Users/amv10802/documents/Baruch C++/homework/Level 9/9E/TestMultiple/");
//	xl.MakeVisible(true);
//	
//		// Test with multiple volatilities
//	std::vector<double> S_range = produceMeshArray(50.0, 150.0, 5.0);
//	std::vector<double> volatilities = {0.10, 0.20, 0.30, 0.40, 0.50};
//	
//	OptionData baseData = {100.0, 0.25, 0.05, 0.20, 100.0, 0.05, 'C'};
//	
//	std::list<std::string> labels;
//	std::list<std::vector<double>> curves;
//	
//	for (double vol : volatilities) {
//		std::vector<double> prices;
//		std::string label = "σ = " + std::to_string((int)(vol * 100)) + "%";
//		labels.push_back(label);
//		
//		for (double S : S_range) {
//			OptionData data = baseData;
//			data.S = S;
//			data.sig = vol;
//			
//			EuropeanOption option(data);
//			prices.push_back(option.Price());
//		}
//		
//		curves.push_back(prices);
//	}
//	
//	xl.CreateChart(S_range, labels, curves,
//				   "Call Prices - Multiple Volatilities",
//				   "Asset Price (S)",
//				   "Call Price");
//	
//	std::cout << "Generated multiple curves for different volatilities" << std::endl;
//}
//
//void demonstrateHomeworkRequirement()
//{
//	std::cout << "\n=== EXACT HOMEWORK REQUIREMENT DEMONSTRATION ===" << std::endl;
//	std::cout << "Requirement: 'compute option prices for a monotonically increasing" << std::endl;
//	std::cout << "range of underlying values of S, for example 10, 11, 12, …, 50'" << std::endl;
//	
//	ExcelDriverMac xl("/Users/amv10802/documents/Baruch C++/homework/Level 9/9E/HomeworkDemo/");
//	xl.MakeVisible(true);
//	
//		// Use Batch 1 parameters as specified in homework
//	OptionData batch1Data = {65.0, 0.25, 0.08, 0.30, 60.0, 0.08, 'C'};
//	
//	std::cout << "\nUsing Batch 1 parameters:" << std::endl;
//	std::cout << "K = 65, T = 0.25, r = 0.08, sig = 0.30, b = 0.08" << std::endl;
//	
//		// "It will be useful to write a global function that produces a mesh array
//		// of double separated by a mesh size h."
//	std::cout << "\nCreating mesh using global function produceMeshArray()..." << std::endl;
//	std::vector<double> S_values = produceMeshArray(10.0, 50.0, 1.0);
//	
//	std::cout << "Mesh created: " << S_values.size() << " points from "
//	<< S_values.front() << " to " << S_values.back() << std::endl;
//	
//		// "This entails calling the option pricing formulae for each value S and each
//		// computed option price will be stored in a std::vector<double> object."
//	std::vector<double> callPrices;
//	std::vector<double> putPrices;
//	
//	std::cout << "Computing option prices for each S value..." << std::endl;
//	
//	for (double S : S_values) {
//			// Call option
//		OptionData callData = batch1Data;
//		callData.S = S;
//		callData.type = 'C';
//		EuropeanOption callOption(callData);
//		callPrices.push_back(callOption.Price());
//		
//			// Put option
//		OptionData putData = batch1Data;
//		putData.S = S;
//		putData.type = 'P';
//		EuropeanOption putOption(putData);
//		putPrices.push_back(putOption.Price());
//	}
//	
//	std::cout << "Stored " << callPrices.size() << " call prices and "
//	<< putPrices.size() << " put prices in std::vector<double> objects" << std::endl;
//	
//		// Show first few values to verify correctness
//	std::cout << "\nFirst few computed values:" << std::endl;
//	std::cout << "S\tCall Price\tPut Price" << std::endl;
//	for (size_t i = 0; i < std::min(size_t(5), S_values.size()); ++i) {
//		std::cout << std::fixed << std::setprecision(2) << S_values[i] << "\t"
//		<< std::setprecision(6) << callPrices[i] << "\t"
//		<< putPrices[i] << std::endl;
//	}
//	
//		// "Print the output in Excel."
//	std::cout << "\nPrinting output in Excel..." << std::endl;
//	
//	xl.CreateChart(S_values, callPrices,
//				   "Homework Demo - Call Prices",
//				   "Underlying Price S",
//				   "Call Option Price");
//	
//	xl.CreateChart(S_values, putPrices,
//				   "Homework Demo - Put Prices",
//				   "Underlying Price S",
//				   "Put Option Price");
//	
//	std::list<std::string> combinedLabels;
//	combinedLabels.push_back("Call Price");
//	combinedLabels.push_back("Put Price");
//	
//	std::list<std::vector<double>> combinedCurves;
//	combinedCurves.push_back(callPrices);
//	combinedCurves.push_back(putPrices);
//	
//	xl.CreateChart(S_values, combinedLabels, combinedCurves,
//				   "Homework Demo - Combined Option Prices",
//				   "Underlying Price S",
//				   "Option Price");
//	
//	std::cout << "Excel output completed - requirement fulfilled!" << std::endl;
//}
//
//int main()
//{
//	std::cout << "================================================================" << std::endl;
//	std::cout << "GROUP E: EXCEL VISUALIZATION - COMPLETE TEST SUITE" << std::endl;
//	std::cout << "Following Level 9 Homework Specifications Exactly" << std::endl;
//	std::cout << "================================================================" << std::endl;
//	
//	try {
//			// Test 1: Single curve (like TestSingleCurve.cpp)
//		testSingleOptionCurve();
//		
//			// Test 2: Two curves (like TestTwoCurve.cpp)
//		testTwoOptionCurves();
//		
//			// Test 3: Multiple curves (like TestMultipleCurve.cpp)
//		testMultipleOptionCurves();
//		
//			// Test 4: Exact homework requirement demonstration
//		demonstrateHomeworkRequirement();
//		
//		std::cout << "\n================================================================" << std::endl;
//		std::cout << "ALL TESTS COMPLETED SUCCESSFULLY" << std::endl;
//		std::cout << "================================================================" << std::endl;
//		std::cout << "Generated test outputs:" << std::endl;
//		std::cout << "1. Single option curve test" << std::endl;
//		std::cout << "2. Two option curves test" << std::endl;
//		std::cout << "3. Multiple option curves test" << std::endl;
//		std::cout << "4. Exact homework requirement demonstration" << std::endl;
//		std::cout << std::endl;
//		std::cout << "All requirements fulfilled:" << std::endl;
//		std::cout << "✓ Global mesh function implemented" << std::endl;
//		std::cout << "✓ Monotonically increasing S range (10, 11, 12, ..., 50)" << std::endl;
//		std::cout << "✓ Option pricing formulae called for each S" << std::endl;
//		std::cout << "✓ Results stored in std::vector<double> objects" << std::endl;
//		std::cout << "✓ Output printed to Excel" << std::endl;
//		std::cout << "✓ Integration with existing EuropeanOption classes" << std::endl;
//		std::cout << "================================================================" << std::endl;
//		
//	} catch (const std::exception& e) {
//		std::cerr << "Error: " << e.what() << std::endl;
//		return 1;
//	}
//	
//	return 0;
//}
