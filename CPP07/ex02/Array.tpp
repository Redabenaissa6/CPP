#ifndef ARRAY_TPP
# define ARRAY_TPP

# include "Array.hpp"

// Empty array: nothing to allocate
template <typename T>
Array<T>::Array(void) : _data(NULL), _size(0)
{
}

// The "()" after new T[n] initializes the elements (an int becomes 0)
template <typename T>
Array<T>::Array(unsigned int n) : _data(new T[n]()), _size(n)
{
}

// Start empty, then reuse the assignment operator
template <typename T>
Array<T>::Array(Array const &other) : _data(NULL), _size(0)
{
	*this = other;
}

// Deep copy: each array gets its own memory
template <typename T>
Array<T>	&Array<T>::operator=(Array const &other)
{
	if (this != &other)		// protects against a = a
	{
		// Allocate first: if new fails, our old data is still intact
		T	*copy = new T[other._size]();

		for (unsigned int i = 0; i < other._size; i++)
			copy[i] = other._data[i];
		delete[] _data;		// free the old memory (safe on NULL)
		_data = copy;
		_size = other._size;
	}
	return (*this);
}

template <typename T>
Array<T>::~Array(void)
{
	delete[] _data;
}

// index is unsigned: -1 becomes a huge number, so it is caught too
template <typename T>
T	&Array<T>::operator[](unsigned int index)
{
	if (index >= _size)
		throw OutOfBoundsException();
	return (_data[index]);
}

// Version used when the Array itself is const
template <typename T>
T const	&Array<T>::operator[](unsigned int index) const
{
	if (index >= _size)
		throw OutOfBoundsException();
	return (_data[index]);
}

template <typename T>
unsigned int	Array<T>::size(void) const
{
	return (_size);
}

template <typename T>
char const	*Array<T>::OutOfBoundsException::what(void) const throw()
{
	return ("Array: index out of bounds");
}

#endif
