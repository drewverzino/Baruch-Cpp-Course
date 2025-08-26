//
//  NumericArray.hpp
//  4.2b.3
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef NumericArray_hpp
#define NumericArray_hpp

#include <stdio.h>
#include "Array.hpp"

template <typename T>
class NumericArray : public Array<T>
{
private:
	// No private members needed, inheriting from Array<T> is sufficient
public:
	// Default constructor
	NumericArray();

	// Constructor with size parameter
	NumericArray(size_t n);

	// Copy constructor
	NumericArray(const NumericArray<T>& source);

	// Destructor
	~NumericArray();

	// Assignment operator
	NumericArray<T>& operator = (const NumericArray<T>& source);

	// Scale operator *
	NumericArray<T> operator * (const T& factor) const;

	// Addition operator +
	NumericArray<T> operator + (const NumericArray<T>& other) const;

	// Dot product
	T DotProduct(const NumericArray<T>& other) const;
};

#ifndef NumericArray_cpp
#include "NumericArray.cpp"
#endif

#endif /* NumericArray_hpp */
