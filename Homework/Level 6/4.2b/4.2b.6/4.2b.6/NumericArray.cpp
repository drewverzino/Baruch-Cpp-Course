//
//  NumericArray.cpp
//  4.2b.6
//
//  Created by Andrew Verzino on 7/10/25.
//

#ifndef NumericArray_cpp
#define NumericArray_cpp

#include "NumericArray.hpp"

// Constructors
template <typename T>
NumericArray<T>::NumericArray() : Array<T>() {}

template <typename T>
NumericArray<T>::NumericArray(size_t n) : Array<T>(n) {}

template <typename T>
NumericArray<T>::NumericArray(const NumericArray<T>& other) : Array<T>(other) {}

template <typename T>
NumericArray<T>::~NumericArray() {}

// Assignment operator
template <typename T>
NumericArray<T>& NumericArray<T>::operator = (const NumericArray<T>& other)
{
    if (this == &other) return *this;
    Array<T>::operator=(other);
    return *this;
}

// Scale operator
template <typename T>
NumericArray<T> NumericArray<T>::operator * (const T& factor) const
{
    NumericArray<T> result(this->Size());
    for (int i = 0; i < this->Size(); ++i)
    {
        result[i] = (*this)[i] * factor;
    }
    return result;
}

// Addition operator
template <typename T>
NumericArray<T> NumericArray<T>::operator + (const NumericArray<T>& other) const
{
    if (this->Size() != other.Size())
        throw std::length_error("Arrays must have the same size for addition.");
    NumericArray<T> result(this->Size());
    for (int i = 0; i < this->Size(); ++i)
    {
        result[i] = (*this)[i] + other[i];
    }
    return result;
}

// Dot product
template <typename T>
T NumericArray<T>::DotProduct(const NumericArray<T>& other) const
{
    if (this->Size() != other.Size())
        throw std::length_error("Arrays must have the same size for dot product.");
    T sum = T();
    for (int i = 0; i < this->Size(); ++i)
    {
        sum = sum + ((*this)[i] * other[i]);
    }
    return sum;
}

#endif
