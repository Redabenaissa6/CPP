#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <iterator>
#include <exception>
#include "easyfind.hpp"

// Searches "value" in any container and prints the result
template <typename T>
void	test(T const &container, int value)
{
	try
	{
		typename T::const_iterator	it = easyfind(container, value);

		std::cout << value << " found at position "
			<< std::distance(container.begin(), it) << std::endl;
	}
	catch (std::exception const &e)
	{
		std::cout << value << ": " << e.what() << std::endl;
	}
}

int	main(void)
{
	// The same easyfind works with different containers
	std::vector<int>	vec;
	std::list<int>		lst;
	std::deque<int>		deq;

	for (int i = 0; i < 5; i++)
	{
		vec.push_back(i * 10);		// 0 10 20 30 40
		lst.push_back(i * 10);
		deq.push_back(i * 10);
	}
	vec.push_back(20);				// a duplicate: the FIRST 20 must be found

	std::cout << "--- vector ---" << std::endl;
	test(vec, 20);		// position 2, not 5
	test(vec, 0);		// first element
	test(vec, 40);		// last of the original values
	test(vec, 99);		// not found

	std::cout << "--- list ---" << std::endl;
	test(lst, 30);
	test(lst, -5);

	std::cout << "--- deque ---" << std::endl;
	test(deq, 10);
	test(deq, 11);

	std::cout << "--- empty container ---" << std::endl;
	std::vector<int>	empty;
	test(empty, 1);

	// With a non-const container the iterator can modify the element
	std::cout << "--- modify through the iterator ---" << std::endl;
	*easyfind(vec, 30) = 33;
	test(vec, 30);		// not found anymore
	test(vec, 33);		// found
	return (0);
}
