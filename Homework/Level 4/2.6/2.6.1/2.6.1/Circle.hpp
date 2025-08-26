//
//  Circle.hpp
//  2.6.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#ifndef Circle_hpp
#define Circle_hpp

#include "Point.hpp"
#include <iostream>
#include <string>
#include <sstream>

namespace Verzino
{

	namespace CAD
	{

		class Circle
		{
		private:
			Point   m_centre;   // The center point of the circle (composition)
			double  m_radius;   // The radius of the circle (should be non-negative)

		public:
			//-----------------------------------------------------------
			// Constructors / Destructor
			//-----------------------------------------------------------

			// Default constructor: initializes center at (0,0) and radius to 1.0
			Circle();

			// Custom constructor: initializes center and radius to given values
			Circle(const Point& pt, double r);

			// Copy constructor: creates a new Circle as a copy of another
			Circle(const Circle& other);

			// Destructor: cleans up resources (none needed here)
			~Circle();

			//-----------------------------------------------------------
			// Accessors (Getters)
			//-----------------------------------------------------------

			// Returns the center point of the circle
			Point CentrePoint() const;

			// Returns the radius of the circle
			double Radius() const;

			//-----------------------------------------------------------
			// Modifiers (Setters)
			//-----------------------------------------------------------

			// Sets the center point of the circle
			void CentrePoint(const Point& pt);

			// Sets the radius of the circle
			void Radius(double r);

			//-----------------------------------------------------------
			// Utility Functions
			//-----------------------------------------------------------

			// Calculates and returns the diameter of the circle (2 * radius)
			double Diameter() const;

			// Calculates and returns the area of the circle (π * r^2)
			double Area() const;

			// Calculates and returns the circumference of the circle (2 * π * r)
			double Circumference() const;

			// Returns a string representation of the circle, including center and radius
			std::string ToString() const;

			//-----------------------------------------------------------
			// Operator Overloading
			//-----------------------------------------------------------

			// Assignment operator: assigns another circle's values to this one
			Circle& operator = (const Circle& source);

			//-----------------------------------------------------------
			// Stream Insertion Operator (friend)
			//-----------------------------------------------------------

			// Overloads the << operator to allow easy printing of Circle objects
			friend std::ostream& operator << (std::ostream& os, const Circle& c);
		};

		//---------------------------------------------------------------
		// Inline implementations for simple getter/setter methods
		//---------------------------------------------------------------

		// Returns the center point of the circle
		inline Point Circle::CentrePoint() const
		{
			return m_centre;
		}

		// Returns the radius of the circle
		inline double Circle::Radius() const
		{
			return m_radius;
		}

		// Sets the center point of the circle
		inline void Circle::CentrePoint(const Point& pt)
		{
			m_centre = pt;
		}

		// Sets the radius of the circle
		inline void Circle::Radius(double r)
		{
			m_radius = r;
		}

	}

}

#endif /* Circle_hpp */
