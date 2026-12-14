#include <iostream>
#include <string>
#include "iter.hpp"

// Read only: takes a const reference
template <typename T>
void	print(T const &x)
{
	std::cout << x << std::endl;
}

// Modifies the element: takes a non-const reference
template <typename T>
void	increment(T &x)
{
	x++;
}

// A normal (non-template) function works too
void	addMark(std::string &s)
{
	s += "!";
}

int	main(void)
{
	int					numbers[] = {0, 1, 2, 3, 4};
	const int			constants[] = {42, 42, 42, 42, 42};
	std::string			words[] = {"hello", "world"};

	std::cout << "--- non-const int array, incremented ---" << std::endl;
	// iter(numbers, 5, increment<int>);
	iter(numbers, 5, print<int>);

	// iter(constants, 3, increment<int>) would not compile: they are const
	std::cout << "--- const array ---" << std::endl;
	iter(constants, 5, print<int>);

	std::cout << "--- string array, modified ---" << std::endl;
	iter(words, 2, addMark);
	iter(words, 2, print<std::string>);

	return (0);
}
