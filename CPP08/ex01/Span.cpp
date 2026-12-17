#include "Span.hpp"
#include <algorithm>	// sort, min_element, max_element
#include <numeric>		// adjacent_difference

Span::Span(void) : _max(0)
{
}

Span::Span(unsigned int n) : _max(n)
{
}

// std::vector already copies itself correctly, so the default copy of
// each member is what we want (no raw memory to manage here).
Span::Span(Span const &other) : _max(other._max), _numbers(other._numbers)
{
}

Span	&Span::operator=(Span const &other)
{
	if (this != &other)
	{
		_max = other._max;
		_numbers = other._numbers;
	}
	return (*this);
}

Span::~Span(void)
{
}

void	Span::addNumber(int number)
{
	if (_numbers.size() >= _max)
		throw FullException();
	_numbers.push_back(number);
}

// The shortest span is NOT just "the two lowest numbers": it is the
// smallest gap between two numbers that are neighbours once sorted.
// Example: 6 3 17 9 11 -> sorted 3 6 9 11 17 -> gaps 3 3 2 6 -> 2
// (Assumes the gaps fit in an int.)
int	Span::shortestSpan(void) const
{
	if (_numbers.size() < 2)
		throw NoSpanException();

	std::vector<int>	sorted(_numbers);			// work on a copy
	std::sort(sorted.begin(), sorted.end());

	// gaps[i] = sorted[i] - sorted[i - 1]  (gaps[0] is just sorted[0])
	std::vector<int>	gaps(sorted.size());
	std::adjacent_difference(sorted.begin(), sorted.end(), gaps.begin());

	// begin() + 1 skips gaps[0], which is not a real gap
	return (*std::min_element(gaps.begin() + 1, gaps.end()));
}

// The longest span is simply biggest - smallest
int	Span::longestSpan(void) const
{
	if (_numbers.size() < 2)
		throw NoSpanException();
	return (*std::max_element(_numbers.begin(), _numbers.end())
		- *std::min_element(_numbers.begin(), _numbers.end()));
}

char const	*Span::FullException::what(void) const throw()
{
	return ("Span: already full");
}

char const	*Span::NoSpanException::what(void) const throw()
{
	return ("Span: not enough numbers to find a span");
}
