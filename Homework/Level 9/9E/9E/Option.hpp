//
//  Option.hpp
//  9A
//
//  Created by Andrew Verzino on 7/22/25.
//

#ifndef Option_hpp
#define Option_hpp

template <typename T>
class Option
{
public:
	// Virtual destructor to ensure proper cleanup of derived classes
	virtual ~Option() {}
	
	// --- Core Pricing Interface ---
	// Pure virtual functions that must be implemented by derived classes.
	virtual double Price() const = 0;
	virtual double Delta() const = 0;
	virtual double Gamma() const = 0;
	
	// --- Numerical Approximation of Greeks (Common to all options) ---
	// This is required for Group A, Question d on Greeks.
	double DeltaDividedDifference(double h)
	{
		// Cast 'this' to the derived type to access its members and Price() method.
		T& derived = static_cast<T&>(*this);
		double originalS = derived.GetS();
		
		derived.SetS(originalS + h);
		double p1 = derived.Price();
		
		derived.SetS(originalS - h);
		double p2 = derived.Price();
		
		derived.SetS(originalS); // Restore S
		return (p1 - p2) / (2.0 * h);
	}
	
	double GammaDividedDifference(double h)
	{
		T& derived = static_cast<T&>(*this);
		double originalS = derived.GetS();
		
		derived.SetS(originalS + h);
		double p1 = derived.Price();
		
		derived.SetS(originalS);
		double p2 = derived.Price();
		
		derived.SetS(originalS - h);
		double p3 = derived.Price();
		
		derived.SetS(originalS); // Restore S
		return (p1 - 2.0 * p2 + p3) / (h * h);
	}
};

#endif /* Option_hpp */
