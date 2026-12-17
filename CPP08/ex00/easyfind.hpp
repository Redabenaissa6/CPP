#ifndef EASYFIND_HPP
# define EASYFIND_HPP

# include <algorithm>	// std::find
# include <stdexcept>	// std::runtime_error

// T is any sequence container of int (vector, list, deque...).
// std::find walks the container and returns an iterator on the FIRST
// element equal to "value", or container.end() if there is none.
// If nothing is found we throw an exception.
// (Associative containers such as map are not handled, as allowed.)
template <typename T>
typename T::iterator	easyfind(T &container, int value)
{
	typename T::iterator	it = std::find(container.begin(), container.end(), value);

	if (it == container.end())
		throw std::runtime_error("easyfind: value not found");
	return (it);
}

// Same thing for a const container: we must return a const_iterator,
// because a const container does not allow modifying its elements.
template <typename T>
typename T::const_iterator	easyfind(T const &container, int value)
{
	typename T::const_iterator	it = std::find(container.begin(), container.end(), value);

	if (it == container.end())
		throw std::runtime_error("easyfind: value not found");
	return (it);
}

#endif
