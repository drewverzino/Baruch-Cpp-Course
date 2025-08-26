//
//  OptionData.hpp
//  9A
//
//  Created by Andrew Verzino on 7/22/25.
//

#ifndef OptionData_hpp
#define OptionData_hpp

struct OptionData
{
	double K;    // Strike price
	double T;    // Expiry time (in years)
	double r;    // Risk-free interest rate
	double sig;  // Volatility
	double S;    // Current asset price
	double b;    // Cost of carry
	char type;   // 'C' for Call, 'P' for Put
};

#endif /* OptionData_hpp */
