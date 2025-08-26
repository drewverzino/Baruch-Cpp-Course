//
//  Point.hpp
//  2.6.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#ifndef Point_hpp
#define Point_hpp

#include <iostream>
#include <string>
#include <sstream>
#include <cmath>

namespace Verzino
{

	namespace CAD
	{

		class Point
		{
		private:
			double  m_x;    // x-coordinate of the point
			double  m_y;    // y-coordinate of the point

		public:
			//-----------------------------------------------------------
			// Constructors / Destructor
			//-----------------------------------------------------------

			// Default constructor: initializes point at (0,0)
			Point();

			// Custom constructor: initializes point at (x, y)
			Point(double x, double y);

			// Copy constructor: creates a new Point as a copy of another
			Point(const Point& other);

			// Single-value constructor: initializes both coordinates to x
			explicit Point(double x);

			// Destructor: cleans up resources (none needed here)
			~Point();

			//-----------------------------------------------------------
			// Operator Overloading
			//-----------------------------------------------------------

			// Unary minus operator: returns a point with negated coordinates
			Point operator - () const;

			// Scalar multiplication: returns a point scaled by a factor
			Point operator * (double factor) const;

			// Addition: returns the sum of two points
			Point operator + (const Point& p) const;

			// Equality: checks if two points are equal
			bool operator == (const Point& p) const;

			// Assignment operator: assigns another point's values to this one
			Point& operator = (const Point& source);

			// Compound assignment for scaling
			Point& operator *= (double factor);

			//-----------------------------------------------------------
			// Accessors (Getters)
			//-----------------------------------------------------------

			// Returns the x-coordinate of the point
			double X() const;

			// Returns the y-coordinate of the point
			double Y() const;

			//-----------------------------------------------------------
			// Mutators (Setters)
			//-----------------------------------------------------------

			// Sets the x-coordinate of the point
			void X(double x);

			// Sets the y-coordinate of the point
			void Y(double y);

			//-----------------------------------------------------------
			// Utility Functions
			//-----------------------------------------------------------

			// Returns a string representation of the point
			std::string ToString() const;

			// Calculates and returns the distance from the origin
			double Distance() const;

			// Calculates and returns the distance to another point
			double Distance(const Point& p) const;

			//-----------------------------------------------------------
			// Stream Insertion Operator (friend)
			//-----------------------------------------------------------

			// Overloads the << operator to allow easy printing of Point objects
			friend std::ostream& operator << (std::ostream& os, const Point& p);
		};

		//---------------------------------------------------------------
		// Inline implementations for simple getter/setter methods
		//---------------------------------------------------------------

		// Returns the x-coordinate of the point
		inline double Point::X() const
		{
			return m_x;
		}

		// Returns the y-coordinate of the point
		inline double Point::Y() const
		{
			return m_y;
		}

		// Sets the x-coordinate of the point
		inline void Point::X(double x)
		{
			m_x = x;
		}

		// Sets the y-coordinate of the point
		inline void Point::Y(double y)
		{
			m_y = y;
		}

		// Global operator for scalar multiplication (factor * Point)
		Point operator * (double factor, const Point& p);

	}

}

#endif /* Point_hpp */
