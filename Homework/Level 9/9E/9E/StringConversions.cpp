// StringConversions.cpp
//
// Handy string functions
//
// DD 205-12-3 kick-off
//
// (C) Datasim Education BV 2006
//

#ifndef StringConversions_CPP
#define StringConversions_CPP

#include <vector>
#include "StringConversions.hpp"
#include <string>
#include <iomanip>
#include <sstream>


// Simple and useful string converters
std::string getString(long j)
{
	return std::to_string(j);
}

std::string getString(int j)
{
	return std::to_string(j);
}
std::string getString(size_t j)
{
	return std::to_string(j);
}

std::string getString(double d)
{
	std::ostringstream oss;
	oss << std::fixed << std::setprecision(10) << d; // Set precision to 10 decimal places
	return oss.str();
}

std::list<std::string> convertToString(const std::vector<double>& arr)
{
	std::list<std::string> result;

	for (const auto& val : arr)
	{
		result.push_back(getString(val));
	}

	return result;
}

#endif
