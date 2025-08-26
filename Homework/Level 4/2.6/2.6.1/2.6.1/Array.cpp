//
//  Array.cpp
//  2.6.1
//
//  Created by Andrew Verzino on 6/29/25.
//

#include "Array.hpp"
using Verzino::Containers::Array;
using Verzino::CAD::Point;

/*---------------- Default constructor -------------------------------
  Allocates an array of 10 Points and sets the size to 10.
--------------------------------------------------------------------*/
Array::Array()
{
    m_data = new Point[10];
    m_size = 10;
}

/*---------------- Constructor with size parameter -------------------
  Allocates an array of n Points and sets the size to n.
  @param n: Number of elements in the array.
--------------------------------------------------------------------*/
Array::Array(size_t n)
{
    m_data = new Point[n];
    m_size = n;
}

/*---------------- Copy constructor ----------------------------------
  Creates a new Array as a deep copy of another Array.
  @param source: Array to copy from.
--------------------------------------------------------------------*/
Array::Array(const Array& source)
{
    m_size = source.m_size;
    m_data = new Point[m_size];
    for (size_t i = 0; i < m_size; i++)
    {
        m_data[i] = source.m_data[i];
    }
}

/*---------------- Destructor ----------------------------------------
  Deallocates the dynamic array memory.
--------------------------------------------------------------------*/
Array::~Array()
{
    delete[] m_data;
}

/*---------------- Assignment operator -------------------------------
  Assigns another array's values to this one.
  Performs deep copy and handles self-assignment.
  @param source: Array to assign from.
  @return: Reference to this array.
--------------------------------------------------------------------*/
Array& Array::operator = (const Array& source)
{
    if (this == &source)
    {
        return *this; // Self-assignment, do nothing
    }

    delete[] m_data; // Clean up old memory
    m_size = source.m_size;
    m_data = new Point[m_size];
    for (size_t i = 0; i < m_size; i++)
    {
        m_data[i] = source.m_data[i];
    }
    return *this;
}

/*---------------- SetElement ----------------------------------------
  Sets the element at the given index to the provided Point.
  Does nothing if the index is out of bounds.
  @param index: Index to set.
  @param element: Point to assign.
--------------------------------------------------------------------*/
void Array::SetElement(size_t index, const Point& element)
{
    if (index < m_size)
    {
        m_data[index] = element;
    }
}

/*---------------- GetElement ----------------------------------------
  Gets the element at the given index (by value).
  Returns the first element if the index is out of bounds.
  @param index: Index to get.
  @return: Point at the given index.
--------------------------------------------------------------------*/
Point Array::GetElement(size_t index) const
{
    if (index < m_size)
    {
        return m_data[index];
    }
    return m_data[0]; // Out of bounds: return first element
}

/*---------------- Index operator (non-const) ------------------------
  Returns a reference to the element at the given index.
  Returns reference to the first element if index is out of bounds.
  @param index: Index to access.
  @return: Reference to Point at the given index.
--------------------------------------------------------------------*/
Point& Array::operator [] (size_t index)
{
    if (index < m_size)
    {
        return m_data[index];
    }
    return m_data[0]; // Out of bounds: return reference to first element
}

/*---------------- Index operator (const) ----------------------------
  Returns a const reference to the element at the given index.
  Returns reference to the first element if index is out of bounds.
  @param index: Index to access.
  @return: Const reference to Point at the given index.
--------------------------------------------------------------------*/
const Point& Array::operator [] (size_t index) const
{
    if (index < m_size)
    {
        return m_data[index];
    }
    return m_data[0]; // Out of bounds: return reference to first element
}

/*---------------- Size ----------------------------------------------
  Returns the size of the array.
  @return: Number of elements in the array.
--------------------------------------------------------------------*/
size_t Array::Size() const
{
    return m_size;
}

/*---------------- Stream insertion operator -------------------------
  Overloads the << operator to allow easy printing of Array objects.
  Prints all elements in the array, separated by commas.
  @param os: Output stream.
  @param arr: Array to print.
  @return: Reference to the output stream.
--------------------------------------------------------------------*/
namespace Verzino
{
namespace Containers
{

std::ostream& operator << (std::ostream& os, const Array& arr)
{
    os << "[";
    for (size_t i = 0; i < arr.Size(); ++i)
    {
        os << arr[i];
        if (i != arr.Size() - 1)
        {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

} // namespace Containers
} // namespace Verzino
