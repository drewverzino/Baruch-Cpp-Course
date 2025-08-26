////
////  OptionPricingRange.cpp
////  9E
////
////  Created by Andrew Verzino on 7/26/25.
////
//
//#include "ExcelDriverMac.hpp"
//#include "Utilities.hpp"
//#include <cmath>
//#include <vector>
//#include <iostream>
//
//	// Black-Scholes option pricing functions
//double normalCDF(double x) {
//		// Approximation of cumulative normal distribution
//	return 0.5 * (1.0 + std::erf(x / std::sqrt(2.0)));
//}
//
//double blackScholesCall(double S, double K, double T, double r, double sigma, double q = 0.0) {
//	if (S <= 0 || T <= 0) return 0.0;
//	
//	double d1 = (std::log(S/K) + (r - q + 0.5*sigma*sigma)*T) / (sigma*std::sqrt(T));
//	double d2 = d1 - sigma*std::sqrt(T);
//	
//	return S * std::exp(-q*T) * normalCDF(d1) - K * std::exp(-r*T) * normalCDF(d2);
//}
//
//double blackScholesPut(double S, double K, double T, double r, double sigma, double q = 0.0) {
//	if (S <= 0 || T <= 0) return K * std::exp(-r*T);
//	
//	double callPrice = blackScholesCall(S, K, T, r, sigma, q);
//	return callPrice - S * std::exp(-q*T) + K * std::exp(-r*T);
//}
//
//	// Global function to create mesh array separated by mesh size h
//std::vector<double> createUniformMesh(double start, double end, double h) {
//	std::vector<double> mesh;
//	
//	if (h <= 0) {
//		std::cerr << "Error: mesh size h must be positive" << std::endl;
//		return mesh;
//	}
//	
//	for (double x = start; x <= end + 1e-10; x += h) { // Small epsilon for floating point precision
//		mesh.push_back(x);
//	}
//	
//	return mesh;
//}
//
//	// Overloaded version: create mesh with specified number of points
//std::vector<double> createUniformMesh(double start, double end, int numPoints) {
//	std::vector<double> mesh;
//	
//	if (numPoints <= 1) {
//		std::cerr << "Error: number of points must be > 1" << std::endl;
//		return mesh;
//	}
//	
//	double h = (end - start) / (numPoints - 1);
//	
//	for (int i = 0; i < numPoints; ++i) {
//		mesh.push_back(start + i * h);
//	}
//	
//	return mesh;
//}
//
//int main()
//{
//	std::cout << "============================================" << std::endl;
//	std::cout << "Group E Part (B) - Option Pricing Analysis" << std::endl;
//	std::cout << "Monotonically Increasing S Values" << std::endl;
//	std::cout << "============================================" << std::endl;
//	
//		// Option parameters
//	double K = 100.0;      // Strike price
//	double T = 0.25;       // Time to expiration (3 months)
//	double r = 0.05;       // Risk-free rate (5%)
//	double sigma = 0.20;   // Volatility (20%)
//	double q = 0.0;        // Dividend yield
//	
//	std::cout << "Option Parameters:" << std::endl;
//	std::cout << "Strike (K): $" << K << std::endl;
//	std::cout << "Time to expiry (T): " << T << " years" << std::endl;
//	std::cout << "Risk-free rate (r): " << (r*100) << "%" << std::endl;
//	std::cout << "Volatility (σ): " << (sigma*100) << "%" << std::endl;
//	std::cout << std::endl;
//	
//		// Create monotonically increasing range of S values: 10, 11, 12, ..., 50
//	std::cout << "Creating mesh of underlying asset prices..." << std::endl;
//	
//		// Method 1: Using mesh size h = 1.0
//	auto S_values_h1 = createUniformMesh(10.0, 50.0, 1.0);
//	std::cout << "Method 1 (h=1.0): " << S_values_h1.size() << " points from $"
//	<< S_values_h1.front() << " to $" << S_values_h1.back() << std::endl;
//	
//		// Method 2: Using mesh size h = 0.5 for finer resolution
//	auto S_values_h05 = createUniformMesh(10.0, 50.0, 0.5);
//	std::cout << "Method 2 (h=0.5): " << S_values_h05.size() << " points from $"
//	<< S_values_h05.front() << " to $" << S_values_h05.back() << std::endl;
//	
//		// Method 3: Using specified number of points
//	auto S_values_100pts = createUniformMesh(10.0, 50.0, 101); // 101 points for 10 to 50
//	std::cout << "Method 3 (101 points): " << S_values_100pts.size() << " points" << std::endl;
//	std::cout << std::endl;
//	
//		// Calculate option prices for each S value
//	std::cout << "Computing Black-Scholes option prices..." << std::endl;
//	
//		// Use the h=1.0 method for integer values 10, 11, 12, ..., 50
//	std::vector<double> callPrices;
//	std::vector<double> putPrices;
//	
//	for (double S : S_values_h1) {
//		double callPrice = blackScholesCall(S, K, T, r, sigma, q);
//		double putPrice = blackScholesPut(S, K, T, r, sigma, q);
//		
//		callPrices.push_back(callPrice);
//		putPrices.push_back(putPrice);
//	}
//	
//	std::cout << "Calculated " << callPrices.size() << " call prices and "
//	<< putPrices.size() << " put prices" << std::endl;
//	
//		// Display sample results
//	std::cout << "\nSample Results:" << std::endl;
//	std::cout << "S\tCall Price\tPut Price\tIntrinsic Call\tIntrinsic Put" << std::endl;
//	std::cout << "------------------------------------------------------------" << std::endl;
//	
//	for (size_t i = 0; i < S_values_h1.size(); i += 5) { // Show every 5th value
//		double S = S_values_h1[i];
//		double intrinsicCall = std::max(S - K, 0.0);
//		double intrinsicPut = std::max(K - S, 0.0);
//		
//		std::cout << std::fixed << std::setprecision(2);
//		std::cout << S << "\t" << callPrices[i] << "\t\t" << putPrices[i]
//		<< "\t\t" << intrinsicCall << "\t\t" << intrinsicPut << std::endl;
//	}
//	
//		// Create Excel visualization
//	std::cout << "\nGenerating Excel output..." << std::endl;
//	
//	ExcelDriverMac xl("/Users/amv10802/documents/Baruch C++/homework/Level 9/9E/OptionPricing/");
//	xl.MakeVisible(true);
//	
//		// Create labels for the chart
//	std::list<std::string> labels;
//	labels.push_back("Call Option Price");
//	labels.push_back("Put Option Price");
//	
//		// Create data curves
//	std::list<std::vector<double>> curves;
//	curves.push_back(callPrices);
//	curves.push_back(putPrices);
//	
//		// Generate the chart
//	std::string chartTitle = "Black-Scholes Option Prices (K=$" + std::to_string((int)K) +
//	", T=" + std::to_string(T) + "yr, σ=" + std::to_string((int)(sigma*100)) + "%)";
//	
//	xl.CreateChart(S_values_h1, labels, curves, chartTitle, "Underlying Asset Price ($)", "Option Price ($)");
//	
//		// Also create separate charts for call and put
//	xl.CreateChart(S_values_h1, callPrices, "Call Option Pricing Curve", "Asset Price ($)", "Call Price ($)");
//	xl.CreateChart(S_values_h1, putPrices, "Put Option Pricing Curve", "Asset Price ($)", "Put Price ($)");
//	
//		// Create intrinsic value comparison
//	std::vector<double> intrinsicCalls, intrinsicPuts;
//	for (double S : S_values_h1) {
//		intrinsicCalls.push_back(std::max(S - K, 0.0));
//		intrinsicPuts.push_back(std::max(K - S, 0.0));
//	}
//	
//	std::list<std::string> comparisonLabels;
//	comparisonLabels.push_back("Call Price");
//	comparisonLabels.push_back("Call Intrinsic");
//	comparisonLabels.push_back("Put Price");
//	comparisonLabels.push_back("Put Intrinsic");
//	
//	std::list<std::vector<double>> comparisonCurves;
//	comparisonCurves.push_back(callPrices);
//	comparisonCurves.push_back(intrinsicCalls);
//	comparisonCurves.push_back(putPrices);
//	comparisonCurves.push_back(intrinsicPuts);
//	
//	xl.CreateChart(S_values_h1, comparisonLabels, comparisonCurves,
//				   "Option Prices vs Intrinsic Values", "Asset Price ($)", "Value ($)");
//	
//	std::cout << "Excel output completed!" << std::endl;
//	std::cout << "Generated 4 charts:" << std::endl;
//	std::cout << "1. Combined Call/Put prices" << std::endl;
//	std::cout << "2. Call option pricing curve" << std::endl;
//	std::cout << "3. Put option pricing curve" << std::endl;
//	std::cout << "4. Prices vs intrinsic values comparison" << std::endl;
//	std::cout << std::endl;
//	
//	std::cout << "Group E Part (B) completed successfully!" << std::endl;
//	
//	return 0;
//}
