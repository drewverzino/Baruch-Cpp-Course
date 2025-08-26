//
//  EuropeanOption.cpp
//  9A
//
//  Created by Andrew Verzino on 7/22/25.
//

#include "EuropeanOption.hpp"
#include <cmath> // For sqrt, log, exp

// --- Private Helper Functions ---
void EuropeanOption::Init()
{
	// Initialize the normal distribution object
	normalDist = boost::math::normal_distribution<>(0.0, 1.0);
}

void EuropeanOption::Copy(const EuropeanOption& o2)
{
	// Copy all member data
	T = o2.T;
	K = o2.K;
	sig = o2.sig;
	r = o2.r;
	S = o2.S;
	b = o2.b;
	type = o2.type;
}

// Kernel functions
double EuropeanOption::d1() const
{
	return (std::log(S / K) + (b + (sig * sig) * 0.5) * T) / (sig * sqrt(T));
}

double EuropeanOption::d2() const
{
	return d1() - sig * sqrt(T);
}

// --- Constructors and Destructor ---
EuropeanOption::EuropeanOption(const OptionData& data)
: T(data.T), K(data.K), sig(data.sig), r(data.r), S(data.S), b(data.b), type(data.type)
{
	Init();
}

EuropeanOption::EuropeanOption(const EuropeanOption& o2)
{
	Copy(o2);
	Init();
}

EuropeanOption::~EuropeanOption()
{
}

// --- Operator Overloads ---
EuropeanOption& EuropeanOption::operator = (const EuropeanOption& o2)
{
	// Avoid self-assignment
	if (this == &o2)
	{
		return *this;
	}
	
	Copy(o2);
	return *this;
}

// --- Greek Calculations ---
double EuropeanOption::Vega() const
{
	// Vega is the same for calls and puts
	return S * sqrt(T) * std::exp((b - r) * T) * boost::math::pdf(normalDist, d1());
}

double EuropeanOption::Theta() const
{
	if (type == 'C')
	{
		return CallTheta();
	}
	return PutTheta();
}

double EuropeanOption::CallTheta() const
{
	double term1 = -(S * sig * std::exp((b - r) * T) * boost::math::pdf(normalDist, d1())) / (2 * sqrt(T));
	double term2 = -(b - r) * S * std::exp((b - r) * T) * boost::math::cdf(normalDist, d1());
	double term3 = -r * K * std::exp(-r * T) * boost::math::cdf(normalDist, d2());
	return term1 + term2 + term3;
}

double EuropeanOption::PutTheta() const
{
	double term1 = -(S * sig * std::exp((b - r) * T) * boost::math::pdf(normalDist, d1())) / (2 * sqrt(T));
	double term2 = (b - r) * S * std::exp((b - r) * T) * boost::math::cdf(normalDist, -d1());
	double term3 = r * K * std::exp(-r * T) * boost::math::cdf(normalDist, -d2());
	return term1 + term2 + term3;
}


// --- Interface Implementation ---
double EuropeanOption::Price() const
{
	if (type == 'C')
	{
		return CallPrice();
	}
	return PutPrice();
}

double EuropeanOption::Delta() const
{
	if (type == 'C')
	{
		return CallDelta();
	}
	return PutDelta();
}

double EuropeanOption::Gamma() const
{
	return (boost::math::pdf(normalDist, d1()) * std::exp((b - r) * T)) / (S * sig * sqrt(T));
}

// --- Specific Pricing/Greek Functions ---
double EuropeanOption::CallPrice() const
{
	double n_d1 = boost::math::cdf(normalDist, d1());
	double n_d2 = boost::math::cdf(normalDist, d2());
	return (S * std::exp((b - r) * T) * n_d1) - (K * std::exp(-r * T) * n_d2);
}

double EuropeanOption::PutPrice() const
{
	double n_minus_d1 = boost::math::cdf(normalDist, -d1());
	double n_minus_d2 = boost::math::cdf(normalDist, -d2());
	return (K * std::exp(-r * T) * n_minus_d2) - (S * std::exp((b - r) * T) * n_minus_d1);
}

double EuropeanOption::CallDelta() const
{
	return std::exp((b - r) * T) * boost::math::cdf(normalDist, d1());
}

double EuropeanOption::PutDelta() const
{
	return std::exp((b - r) * T) * (boost::math::cdf(normalDist, d1()) - 1.0);
}

// --- Put-Call Parity ---
double EuropeanOption::PutFromCallParity(double callPrice) const
{
	return callPrice - S + K * std::exp(-r * T);
}

double EuropeanOption::CallFromPutParity(double putPrice) const {
	return putPrice + S - K * std::exp(-r * T);
}

bool EuropeanOption::CheckParity(double callPrice, double putPrice, double tol) const {
	double lhs = callPrice + K * std::exp(-r * T);
	double rhs = putPrice + S;
	return std::fabs(lhs - rhs) < tol;
}

// --- Accessors for CRTP ---
void EuropeanOption::SetS(double newS)
{
	S = newS;
}

double EuropeanOption::GetS() const
{
	return S;
}

// --- Friend Function Implementation ---
std::ostream& operator << (std::ostream& os, const EuropeanOption& o)
{
	os << "Option Parameters:" << std::endl
	<< "  Type: " << (o.type == 'C' ? "Call" : "Put") << std::endl
	<< "  Asset Price (S): " << o.S << std::endl
	<< "  Strike Price (K): " << o.K << std::endl
	<< "  Expiry (T): " << o.T << std::endl
	<< "  Risk-Free Rate (r): " << o.r << std::endl
	<< "  Volatility (sig): " << o.sig << std::endl
	<< "  Cost of Carry (b): " << o.b << std::endl;
	return os;
}
