//
//  EuropeanOption.hpp
//  9B
//
//  Created by Andrew Verzino on 7/22/25.
//

#ifndef EuropeanOption_hpp
#define EuropeanOption_hpp

#include "Option.hpp"
#include "OptionData.hpp"
#include <boost/math/distributions/normal.hpp>
#include <iostream>

class EuropeanOption : public Option<EuropeanOption>
{
private:
		// Option parameters
	double T, K, sig, r, S, b;
	char type; // 'C' or 'P'
	
		// Gaussian functions from the Boost library
	boost::math::normal_distribution<> normalDist;
	
		// Kernel functions for Black-Scholes (private implementation details)
	void Init();    // Initialize common data
	void Copy(const EuropeanOption& o2); // Copy data
	double d1() const;
	double d2() const;
	
public:
		// --- Constructors and Destructor ---
	EuropeanOption(const OptionData& data); // Parameter constructor
	EuropeanOption(const EuropeanOption& o2); // Copy constructor
	virtual ~EuropeanOption(); // Destructor
	
		// --- Operator Overloads ---
	EuropeanOption& operator = (const EuropeanOption& o2); // Assignment operator
	
		// --- Interface Implementation ---
	double Price() const override;
	double Delta() const override;
	double Gamma() const override;
	
		// --- New Greek Calculations ---
	double Vega() const;
	double Theta() const;
	
		// --- Specific Pricing Functions ---
	double CallPrice() const;
	double PutPrice() const;
	
		// --- Specific Greek Functions ---
	double CallDelta() const;
	double PutDelta() const;
	double CallTheta() const;
	double PutTheta() const;
	
		// --- Put-Call Parity ---
	double PutFromCallParity(double callPrice) const;
	double CallFromPutParity(double putPrice) const;
	bool CheckParity(double callPrice, double putPrice, double tol = 1.0e-6) const;
	
		// --- Public accessors for CRTP ---
	void SetS(double newS);
	double GetS() const;
	
		// Friend function for stream output
	friend std::ostream& operator << (std::ostream& os, const EuropeanOption& o);
};

#endif /* EuropeanOption_hpp */
