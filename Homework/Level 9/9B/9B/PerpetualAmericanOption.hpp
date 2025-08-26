//
//  PerpetualAmericanOption.hpp
//  9B
//
//  Created by Andrew Verzino on 7/22/25.
//

#ifndef PerpetualAmericanOption_hpp
#define PerpetualAmericanOption_hpp

#include "Option.hpp"
#include "OptionData.hpp"
#include <iostream>

class PerpetualAmericanOption : public Option<PerpetualAmericanOption>
{
private:
	// Option parameters
	double K, sig, r, S, b;
	char type; // 'C' or 'P'
	
	// Private helper functions
	void Init();
	void Copy(const PerpetualAmericanOption& o2);
	double y1() const;
	double y2() const;
	
public:
	// --- Constructors and Destructor ---
	PerpetualAmericanOption(); // Default constructor
	PerpetualAmericanOption(const OptionData& data); // Parameter constructor
	PerpetualAmericanOption(const PerpetualAmericanOption& o2); // Copy constructor
	virtual ~PerpetualAmericanOption(); // Destructor
	
	// --- Operator Overloads ---
	PerpetualAmericanOption& operator = (const PerpetualAmericanOption& o2); // Assignment operator
	
	// --- Interface Implementation ---
	double Price() const override;
	double Delta() const override;
	double Gamma() const override;
	
	// --- Specific Pricing Functions ---
	double CallPrice() const;
	double PutPrice() const;
	
	// --- Public accessors for CRTP ---
	void SetS(double newS);
	double GetS() const;
	
	// Friend function for stream output
	friend std::ostream& operator << (std::ostream& os, const PerpetualAmericanOption& o);
};

#endif /* PerpetualAmericanOption_hpp */
