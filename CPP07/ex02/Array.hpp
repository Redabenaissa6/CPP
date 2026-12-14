#ifndef ARRAY_HPP
# define ARRAY_HPP

# include <cstddef>
# include <exception>

template <typename T>
class Array
{
	public:
		Array(void);							// empty array
		explicit Array(unsigned int n);			// n default elements
		Array(Array const &other);				// copy constructor
		Array	&operator=(Array const &other);	// copy assignment
		~Array(void);

		T			&operator[](unsigned int index);		// read and write
		T const		&operator[](unsigned int index) const;	// read only

		unsigned int	size(void) const;

		class OutOfBoundsException : public std::exception
		{
			public:
				virtual char const	*what(void) const throw();
		};

	private:
		T				*_data;
		unsigned int	_size;
};

// The compiler must see the template code, so we include it here
# include "Array.tpp"

#endif
