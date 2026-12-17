#ifndef SPAN_HPP
# define SPAN_HPP

# include <vector>
# include <iterator>
# include <exception>
# include <cstddef>

class Span
{
	private:
		unsigned int		_max;		// maximum number of elements
		std::vector<int>	_numbers;	// the stored numbers
	public:
		Span(void);							// Orthodox Canonical Form
		explicit Span(unsigned int n);		// can store at most n numbers
		Span(Span const &other);
		Span	&operator=(Span const &other);
		~Span(void);

		void	addNumber(int number);

		// Adds a whole range of iterators in one call (any container)
		template <typename Iterator>
		void	addRange(Iterator first, Iterator last);

		int		shortestSpan(void) const;
		int		longestSpan(void) const;

		class FullException : public std::exception
		{
			public:
				virtual char const	*what(void) const throw();
		};
		class NoSpanException : public std::exception
		{
			public:
				virtual char const	*what(void) const throw();
		};

};

// Template: the implementation must be visible, so it stays in the header
template <typename Iterator>
void	Span::addRange(Iterator first, Iterator last)
{
	std::size_t	freeSpace = _max - _numbers.size();

	// Check BEFORE inserting: we never end up with half the range added
	if (static_cast<std::size_t>(std::distance(first, last)) > freeSpace)
		throw FullException();
	_numbers.insert(_numbers.end(), first, last);
}

#endif
