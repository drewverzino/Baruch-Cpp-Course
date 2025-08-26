//
//  Line.hpp
//  2.6.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#ifndef Line_hpp
#define Line_hpp

#include "Point.hpp"
#include <iostream>
#include <string>
#include <sstream>

namespace Verzino
{

	namespace CAD
	{

		class Line
		{
		private:
			Point   m_p1;   // The first endpoint of the line segment
			Point   m_p2;   // The second endpoint of the line segment

		public:
			//-----------------------------------------------------------
			// Constructors / Destructor
			//-----------------------------------------------------------

			// Default constructor: initializes both endpoints at (0,0)
			Line();

			// Custom constructor: initializes endpoints to given values
			Line(const Point& p1, const Point& p2);

			// Copy constructor: creates a new Line as a copy of another
			Line(const Line& other);

			// Destructor: cleans up resources (none needed here)
			~Line();

			//-----------------------------------------------------------
			// Accessors (Getters)
			//-----------------------------------------------------------

			// Returns the first endpoint of the line
			Point P1() const;

			// Returns the second endpoint of the line
			Point P2() const;

			//-----------------------------------------------------------
			// Modifiers (Setters)
			//-----------------------------------------------------------

			// Sets the first endpoint of the line
			void P1(const Point& p1);

			// Sets the second endpoint of the line
			void P2(const Point& p2);

			//-----------------------------------------------------------
			// Utility Functions
			//-----------------------------------------------------------

			// Returns a string representation of the line, including endpoints
			std::string ToString() const;

			// Calculates and returns the length of the line segment
			double Length() const;

			//-----------------------------------------------------------
			// Operator Overloading
			//-----------------------------------------------------------

			// Assignment operator: assigns another line's values to this one
			Line& operator = (const Line& source);

			//-----------------------------------------------------------
			// Stream Insertion Operator (friend)
			//-----------------------------------------------------------

			// Overloads the << operator to allow easy printing of Line objects
			friend std::ostream& operator << (std::ostream& os, const Line& l);
		};

		//---------------------------------------------------------------
		// Inline implementations for simple getter/setter methods
		//---------------------------------------------------------------

		// Returns the first endpoint of the line
		inline Point Line::P1() const
		{
			return m_p1;
		}

		// Returns the second endpoint of the line
		inline Point Line::P2() const
		{
			return m_p2;
		}

		// Sets the first endpoint of the line
		inline void Line::P1(const Point& p1)
		{
			m_p1 = p1;
		}

		// Sets the second endpoint of the line
		inline void Line::P2(const Point& p2)
		{
			m_p2 = p2;
		}

	}

}

#endif /* Line_hpp */
