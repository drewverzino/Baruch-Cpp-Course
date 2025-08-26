//
//  Array.hpp
//  2.6.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#ifndef Array_hpp
#define Array_hpp

#include "Point.hpp"
#include <iostream>
#include <cstddef>

namespace Verzino
{

	namespace Containers
	{

		class Array
		{
		private:
			CAD::Point* m_data;    // Pointer to dynamic array of Points
			size_t m_size;    // Number of elements in the array

		public:
			//-----------------------------------------------------------
			// Constructors / Destructor
			//-----------------------------------------------------------

			// Default constructor: allocates array of 10 Points
			Array();

			// Constructor with size parameter: allocates array of n Points
			Array(size_t n);

			// Copy constructor: creates a new Array as a deep copy of another
			Array(const Array& source);

			// Destructor: deallocates dynamic array memory
			~Array();

			//-----------------------------------------------------------
			// Assignment Operator
			//-----------------------------------------------------------

			// Assignment operator: assigns another array's values to this one
			// Performs deep copy and handles self-assignment
			Array& operator = (const Array& source);

			//-----------------------------------------------------------
			// Element Access
			//-----------------------------------------------------------

			// Sets the element at the given index (does nothing if out of bounds)
			void SetElement(size_t index, const CAD::Point& element);

			// Gets the element at the given index (returns first element if out of bounds)
			CAD::Point GetElement(size_t index) const;

			// Index operator for non-const objects (returns reference)
			// Returns reference to first element if index is out of bounds
			CAD::Point& operator [] (size_t index);

			// Index operator for const objects (returns const reference)
			// Returns reference to first element if index is out of bounds
			const CAD::Point& operator [] (size_t index) const;

			// Returns the size of the array
			size_t Size() const;

			//-----------------------------------------------------------
			// Stream Insertion Operator (friend)
			//-----------------------------------------------------------

			// Overloads the << operator to allow easy printing of Array objects
			friend std::ostream& operator << (std::ostream& os, const Array& arr);
		};

	}

}

#endif /* Array_hpp */
