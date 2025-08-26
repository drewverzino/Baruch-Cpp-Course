//
//  PerpetualAmericanOption.cpp
//  9B
//
//  Created by Andrew Verzino on 7/22/25.
//

#include "PerpetualAmericanOption.hpp"
#include <cmath>
#include <limits> // For std::numeric_limits

// --- Private Helper Functions ---
void PerpetualAmericanOption::Init()
{
	// No complex initialization needed for this class
}

void PerpetualAmericanOption::Copy(const PerpetualAmericanOption& o2)
{
	K = o2.K;
	sig = o2.sig;
	r = o2.r;
	S = o2.S;
	b = o2.b;
	type = o2.type;
}

// Kernel functions
double PerpetualAmericanOption::y1() const
{
	double term1 = 0.5 - (b / (sig * sig));
	double term2 = sqrt(pow((b / (sig * sig)) - 0.5, 2) + (2.0 * r / (sig * sig)));
	return term1 + term2;
}

double PerpetualAmericanOption::y2() const
{
	double term1 = 0.5 - (b / (sig * sig));
	double term2 = sqrt(pow((b / (sig * sig)) - 0.5, 2) + (2.0 * r / (sig * sig)));
	return term1 - term2;
}

// --- Constructors and Destructor ---
PerpetualAmericanOption::PerpetualAmericanOption()
{
	// Default to test values from PDF
	K = 100.0;
	sig = 0.1;
	r = 0.1;
	b = 0.02;
	S = 110.0;
	type = 'C';
	Init();
}

PerpetualAmericanOption::PerpetualAmericanOption(const OptionData& data)
: K(data.K), sig(data.sig), r(data.r), S(data.S), b(data.b), type(data.type)
{
	Init();
}

PerpetualAmericanOption::PerpetualAmericanOption(const PerpetualAmericanOption& o2)
{
	Copy(o2);
	Init();
}

PerpetualAmericanOption::~PerpetualAmericanOption()
{
}

// --- Operator Overloads ---
PerpetualAmericanOption& PerpetualAmericanOption::operator = (const PerpetualAmericanOption& o2)
{
	if (this == &o2)
	{
		return *this;
	}
	Copy(o2);
	return *this;
}

// --- Interface Implementation ---
double PerpetualAmericanOption::Price() const
{
	if (type == 'C')
	{
		return CallPrice();
	}
	return PutPrice();
}

double PerpetualAmericanOption::Delta() const
{
	return std::numeric_limits<double>::quiet_NaN(); // No exact formula provided
}

double PerpetualAmericanOption::Gamma() const
{
	return std::numeric_limits<double>::quiet_NaN(); // No exact formula provided
}

// --- Specific Pricing Functions ---
double PerpetualAmericanOption::CallPrice() const
{
	double y1_val = y1();
		// Guard against division by (y1-1) when y1 ~ 1
	if (std::fabs(y1_val - 1.0) < 1e-12) return 0.0;
	double term = ((y1_val - 1.0) / y1_val) * (S / K);
	return (K / (y1_val - 1.0)) * pow(term, y1_val);
}

double PerpetualAmericanOption::PutPrice() const
{
	double y2_val = y2();
		// Symmetric defensive guard (won't typically trigger for y2)
	if (std::fabs(y2_val - 1.0) < 1e-12) return 0.0;
	double term = ((y2_val - 1.0) / y2_val) * (S / K);
	return (K / (1.0 - y2_val)) * pow(term, y2_val);
}

// --- Accessors for CRTP ---
void PerpetualAmericanOption::SetS(double newS)
{
	S = newS;
}

double PerpetualAmericanOption::GetS() const
{
	return S;
}

// --- Friend Function Implementation ---
std::ostream& operator << (std::ostream& os, const PerpetualAmericanOption& o)
{
	os << "Option Parameters (Perpetual American):" << std::endl
	<< "  Type: " << (o.type == 'C' ? "Call" : "Put") << std::endl
	<< "  Asset Price (S): " << o.S << std::endl
	<< "  Strike Price (K): " << o.K << std::endl
	<< "  Risk-Free Rate (r): " << o.r << std::endl
	<< "  Volatility (sig): " << o.sig << std::endl
	<< "  Cost of Carry (b): " << o.b << std::endl;
	return os;
}
